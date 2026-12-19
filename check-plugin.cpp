#include <QCoreApplication>
#include <QPluginLoader>
#include <QJsonObject>
#include <QDebug>
#include <plugin.h>
int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    if (argc != 2)
        return 1;
    QPluginLoader lib(QString::fromLocal8Bit(argv[1]));
    if (lib.metaData()["IID"].toString() != QLatin1String(PluginFactory_iid))
        return 2;
    if (!qobject_cast<KWin::PluginFactory *>(lib.instance())) {
        qWarning() << lib.errorString();
        return 3;
    }
    // Never construct a live input filter outside KWin.
    return 0;
}
