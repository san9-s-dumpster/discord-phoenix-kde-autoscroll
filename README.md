# Discord Phoenix KDE Autoscroll

A native **KWin plugin** that adds Windows-style middle-click autoscroll to Discord Phoenix on KDE Plasma Wayland. Click the wheel once for hands-free scrolling, or hold it down and drag for a quick scroll. [Sunbird controls](sunbird/README.md) are optional.

## Gestures

| Action | Result |
| --- | --- |
| Click and release the wheel, then move vertically | Scroll until you cancel |
| Hold the wheel and drag beyond the dead zone | Scroll until you release, even if you return to the center first |
| Move back toward the blue marker | Slow down and pause near the starting point |
| Middle-click again or press Escape | Stop |
| Change windows, leave the window, type, click or use the wheel | Cancel autoscroll |

Focus Phoenix first and keep the pointer over the pane you want to scroll. The plugin reserves unmodified middle clicks throughout that window, including links, sidebars and the composer. It passes through normal middle clicks in other applications.

## Install on Arch Linux or CachyOS

Built with KWin 6.8.4 and Qt 6.12 on x86-64. The installer targets the Arch Qt 6 plugin directory. Other distributions may need path or dependency changes. Use a matching KWin runtime and headers. After upgrading KWin, log out and back in before rebuilding.

**Save your work before the first trial.** Native plugins run inside the compositor, so a bug can end the desktop session. Run these commands from a regular user terminal in your Wayland session.

```bash
sudo pacman -S --needed git base-devel cmake ninja kwin qt6-base qt6-declarative qt6-tools kconfig kcoreaddons kwindowsystem
git clone https://github.com/san9-s-dumpster/discord-phoenix-kde-autoscroll.git
cd discord-phoenix-kde-autoscroll
bash discord-phoenix-kde-autoscroll trial
```

The trial builds and tests locally, installs the library under `/usr/lib/qt6/plugins/kwin/plugins/PhoenixScroll.so` with sudo and asks KWin to load it over D-Bus. The file remains installed after logout. Automatic loading is off on a fresh install.

Try both gestures over a long chat. Once they work, enable loading for your KDE login.

```bash
bash discord-phoenix-kde-autoscroll enable
bash discord-phoenix-kde-autoscroll status
```

**Already using a ZIP release?** Run the trial from this checkout. It replaces the existing library and keeps your login entry and settings. If the previous version is still active, log out and back in.

The KWin plugin ID stays `PhoenixScroll` and the Sunbird file stays `phoenix-scroll.js` so existing installations keep their settings and autostart entries.

## Tune the scroll

Choose one method. The [Sunbird integration](sunbird/README.md) offers the controls in Discord and writes the same settings file. For manual tuning, copy the example if you have no existing configuration.

```bash
mkdir -p ~/.config
cp -n phoenixscroll.ini.example ~/.config/phoenixscroll.ini
```

| Key | Default | Meaning |
| --- | --- | --- |
| `Speed` | 1.0 | Multiplier from 0.05 to 5. Try 0.5 for slower movement. |
| `DeadZone` | 10 | Vertical distance in logical pixels, from 2 to 60. Also distinguishes a click from a drag. |
| `MaxSpeed` | 3200 | Limit in scroll units per second, from 100 to 8000. |
| `Marker` | true | Show the origin indicator. Set to false to hide it. |

After a manual edit, reload the installed plugin without rebuilding.

```bash
qdbus6 org.kde.KWin /Plugins org.kde.KWin.Plugins.UnloadPlugin PhoenixScroll
qdbus6 org.kde.KWin /Plugins org.kde.KWin.Plugins.LoadPlugin PhoenixScroll
```

## Update or uninstall

Run `git pull --ff-only` and then `bash discord-phoenix-kde-autoscroll trial` to update. KWin uses a version-specific plugin interface. Rebuild after KWin upgrades. A changed C++ interface may require source updates.

If you installed Sunbird controls, [remove the bridge first](sunbird/README.md#remove) so it cannot load the plugin again.

| Command | Effect |
| --- | --- |
| `bash discord-phoenix-kde-autoscroll disable` | Unload and remove the current user's login entry |
| `bash discord-phoenix-kde-autoscroll remove` | Disable and delete the system-wide library, keeping the INI file |

If Plasma cannot start, switch to a text console with Ctrl+Alt+F3, log in, and remove `~/.config/autostart/phoenix-scroll.desktop`. If you installed the optional bridge, run `bash sunbird/setup.sh remove` from the checkout too. Log out and back in.

## How it works

[plugin.cpp](plugin.cpp) filters KWin input events. It checks window focus, pointer location and the Phoenix app ID or executable path before starting. An 8 ms timer runs only during scrolling. Each tick checks the target again and sends vertical scroll events through KWin. The plugin needs no raw device permissions and reads no messages.

[scroll.h](scroll.h) tracks whether the pointer crossed the vertical threshold while pressed. Beyond that threshold, speed grows with the square of the distance and stops growing at the configured cap. The integrator limits the time step to 35 ms to avoid a large jump after a stall.

## Development and verification

```bash
bash discord-phoenix-kde-autoscroll build
(cd sunbird && python3 -B test.py)
```

The first command runs CTest for gesture transitions, app matching, speed calculations and Qt plugin loading. The second uses Python and Node.js to test the settings transfer with mocked Sunbird and D-Bus calls. Neither command installs the plugin. For live checks, see [Testing](TESTING.md).

## License

[GPL-3.0-or-later](LICENSE). Independent project with no affiliation with Discord, KDE or Sunbird.
