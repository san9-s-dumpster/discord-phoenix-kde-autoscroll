#include "scroll.h"
#include <plugin.h>
#include <input.h>
#include <input_event.h>
#include <pointer_input.h>
#include <workspace.h>
#include <window.h>
#include <wayland_server.h>
#include <core/inputdevice.h>
#include <QPainter>
#include <QPointer>
#include <QSettings>
#include <QTimer>
#include <QRasterWindow>
#include <QStandardPaths>
#include <QFileInfo>
#include <QElapsedTimer>
#include <chrono>
using namespace KWin;

class Origin final : public QRasterWindow {
  public:
    Origin() {
        setFlags(Qt::ToolTip | Qt::FramelessWindowHint | Qt::WindowTransparentForInput |
                 Qt::WindowDoesNotAcceptFocus | Qt::NoDropShadowWindowHint);
        auto f = format();
        f.setAlphaBufferSize(8);
        setFormat(f);
        resize(34, 34);
    }
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setCompositionMode(QPainter::CompositionMode_Source);
        p.fillRect(QRect(0, 0, 34, 34), Qt::transparent);
        p.setRenderHint(QPainter::Antialiasing);
        p.setBrush(QColor(21, 27, 36, 232));
        p.setPen(QPen(QColor(217, 229, 244), 1.4));
        p.drawEllipse(QRectF(1, 1, 32, 32));
        p.setBrush(QColor(107, 205, 255));
        p.setPen(Qt::NoPen);
        p.drawEllipse(QPointF(17, 17), 2.3, 2.3);
        p.setPen(QPen(Qt::white, 2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.drawPolyline(QPolygonF{{13, 11}, {17, 7}, {21, 11}});
        p.drawPolyline(QPolygonF{{13, 23}, {17, 27}, {21, 23}});
    }
};

class Scroll final : public Plugin, public InputEventFilter {
    QPointer<Window> target;
    std::unique_ptr<Origin> marker;
    QTimer tick;
    QElapsedTimer elapsed;
    QPointF origin;
    Phoenix::Motion motion;
    Phoenix::Gesture gesture;
    bool showOrigin = true, swallowMiddleUp = false, injecting = false;
    bool valid(Window *w) const {
        return w && workspace()->activeWindow() == w && input()->pointer()->focus() == w &&
               input()->pointer()->hover() == w && !input()->pointer()->decoration() &&
               !waylandServer()->isScreenLocked() && w->clientGeometry().contains(input()->pointer()->pos());
    }
    void stop() {
        tick.stop();
        gesture = {};
        target.clear();
        if (marker)
            marker->hide();
    }
    void advance() {
        if (!valid(target)) {
            stop();
            return;
        }
        double dt = elapsed.nsecsElapsed() * 1e-9;
        elapsed.restart();
        auto *ptr = input()->pointer();
        const double amount = motion.step(ptr->pos().y() - origin.y(), dt);
        if (amount == 0)
            return;
        using namespace std::chrono;
        const auto now = duration_cast<microseconds>(steady_clock::now().time_since_epoch());
        injecting = true;
        ptr->processAxis(PointerAxis::Vertical, amount, 0, PointerAxisSource::Continuous, false, false, now);
        ptr->processFrame();
        injecting = false;
    }

  public:
    Scroll() : InputEventFilter(InputFilterOrder::InputMethod) {
        QSettings cfg(QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation) +
                          "/phoenixscroll.ini",
                      QSettings::IniFormat);
        auto number = [&](QString key, double fallback, double low, double high) {
            bool ok = false;
            double n = cfg.value(key, fallback).toDouble(&ok);
            return ok && std::isfinite(n) ? std::clamp(n, low, high) : fallback;
        };
        motion.dead = number("DeadZone", 10, 2, 60);
        motion.gain = number("Speed", 1, 0.05, 5);
        motion.cap = number("MaxSpeed", 3200, 100, 8000);
        showOrigin = cfg.value("Marker", true).toBool();
        tick.setTimerType(Qt::PreciseTimer);
        tick.setInterval(8);
        connect(&tick, &QTimer::timeout, this, &Scroll::advance);
        connect(workspace(), &Workspace::windowActivated, this, [this](Window *w) {
            if (tick.isActive() && w != target)
                stop();
        });
        input()->installInputEventFilter(this);
    }
    bool pointerMotion(PointerMotionEvent *e) override {
        if (gesture.held)
            gesture.move(e->position.y() - origin.y(), motion.dead);
        return false;
    }
    bool pointerButton(PointerButtonEvent *e) override {
        if (e->state == PointerButtonState::Released) {
            if (e->button == Qt::MiddleButton && swallowMiddleUp) {
                swallowMiddleUp = false;
                if (gesture.stopOnRelease(e->position.y() - origin.y(), motion.dead))
                    stop();
                return true;
            }
            return false;
        }
        if (e->button == Qt::MiddleButton)
            swallowMiddleUp = false;
        if (tick.isActive()) {
            bool consume = e->button == Qt::MiddleButton && valid(target);
            stop();
            if (consume)
                swallowMiddleUp = true;
            return consume;
        }
        if (e->button != Qt::MiddleButton || e->modifiers != Qt::NoModifier ||
            (e->buttons & ~Qt::MiddleButton))
            return false;
        auto *w = workspace()->activeWindow();
        if (!valid(w))
            return false;
        if (!Phoenix::matches(w->resourceClass().toLower().toStdString()) &&
            !Phoenix::matches(w->desktopFileName().toLower().toStdString()) &&
            QFileInfo(QString("/proc/%1/exe").arg(w->pid())).symLinkTarget() !=
                "/opt/discord-phoenix/bin/discord-phoenix")
            return false;
        target = w;
        origin = e->position;
        swallowMiddleUp = true;
        gesture.press();
        elapsed.start();
        tick.start();
        // Wait until KWin finishes dispatching the button before showing UI.
        if (showOrigin)
            QTimer::singleShot(0, this, [this] {
                if (!tick.isActive() || !valid(target))
                    return;
                if (!marker)
                    marker = std::make_unique<Origin>();
                marker->setPosition(origin.toPoint() - QPoint(17, 17));
                marker->show();
                marker->requestUpdate();
            });
        return true;
    }
    bool keyboardKey(KeyboardKeyEvent *e) override {
        if (tick.isActive() && e->state == KeyboardKeyState::Pressed) {
            bool escape = e->key == Qt::Key_Escape && valid(target);
            stop();
            return escape;
        }
        return false;
    }
    bool pointerAxis(PointerAxisEvent *) override {
        if (!injecting && tick.isActive())
            stop();
        return false;
    }
};

class Factory final : public PluginFactory {
    Q_OBJECT
    Q_PLUGIN_METADATA(IID PluginFactory_iid FILE "metadata.json")
    Q_INTERFACES(KWin::PluginFactory)
  public:
    std::unique_ptr<Plugin> create() const override {
        if (!waylandServer() || !input() || !workspace())
            return {};
        return std::make_unique<Scroll>();
    }
};
#include "plugin.moc"
