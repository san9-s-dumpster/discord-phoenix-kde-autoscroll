# Discord Phoenix KDE Autoscroll for Sunbird

Install the [Discord Phoenix KDE Autoscroll KWin plugin](../README.md) first. KWin handles gestures and scroll events. This optional extension adds settings to Discord on x86-64 Linux. It requires Python 3, systemd user services and qdbus6.

## Install on your KDE desktop

1. From the repository root, run `cd sunbird` and run `bash setup.sh` as your normal user. No sudo. The installer saves your previous phoenixscroll.ini if present.
2. Open Discord Settings → Sunbird → Plugins → + File and select **phoenix-scroll.js**. Keep the filename unchanged. Enable it.
3. Open its settings. Set the speed to 0.5 and press Enter. Test in message history. Switch back to 1 if you prefer the original behavior. The master switch inside the settings turns scrolling on and off. Prefer this switch to disabling the whole plugin, especially across restarts.

Middle-click in a focused Phoenix window, move up or down and press Escape to stop. Changes may end an active scroll. The origin marker, pause distance and maximum speed use the same engine as the original KWin plugin. The engine remains window-wide, so hover over the message list.

## How it works

The JavaScript uses only Sunbird settings, plugin storage and unload callbacks. No Discord permissions, native library downloads or network listener. A systemd user path unit watches ~/.local/share/discord-phoenix/sunbird/storage/phoenix-scroll.json for changes. A short Python process validates settings, updates ~/.config/phoenixscroll.ini and uses qdbus6 to reload only PhoenixScroll when necessary. The previous KWin login entry is untouched and may start scrolling before Sunbird initializes. Keep the Sunbird plugin enabled so its master switch is applied at startup.

Built for standard home directories, systemd user sessions, python3 and qdbus6. After KWin updates the original native plugin may need rebuilding. The file watcher depends on Sunbird's current storage layout.

## Troubleshooting

After changing a setting, run `journalctl --user -u sunbird-scroll.service -n 15 --no-pager` and `systemctl --user status sunbird-scroll.path`. To reapply manually run `systemctl --user start sunbird-scroll.service`. If no settings file appears, check the plugin name, enable it, and press Reapply settings. If using a different Sunbird data path, both the path unit and bridge need adapting.

## Remove

First run `bash setup.sh remove` from this folder. Then remove the JS plugin in Sunbird and log out and back in. This restores the original ini snapshot (or removes the generated ini if none existed). Save any manual edits separately before removal. The KWin library and its autostart stay installed.

## Checks

Run `python3 -B test.py` from this folder with Node.js available to test the JS and helper together using simulated Sunbird settings and D-Bus. These checks do not restart a live compositor or require an active Discord login.
