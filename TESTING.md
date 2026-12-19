# Live checks

Use a KDE Wayland session with Discord Phoenix, a long message history and a second application. Save open work before loading a new build. Start with `bash discord-phoenix-kde-autoscroll trial` and confirm `bash discord-phoenix-kde-autoscroll status` reports Loaded.

1. Click the history, tap the wheel without moving, then move up and down. Verify direction, acceleration and pause inside the dead zone. Press Escape.
2. Hold the wheel, move up 60 pixels and release. Scrolling and the marker should stop immediately. Repeat downward, then repeat while returning to the origin before releasing.
3. Move only a couple of pixels while pressing the wheel. Releasing inside the default dead zone should leave toggle mode active. Middle-click again to exit.
4. Trigger scrolling and switch windows. Confirm scrolling stops. In a browser, middle-click a disposable tab and verify that the browser handles it.
5. If using the optional bridge, change Speed to 0.5 and press Enter. Check the INI and verify slower movement. Disable and re-enable the scroll switch within Sunbird.
6. Enable autostart, log out and back in and repeat the first two checks. Disable it if this is a temporary installation.

For a bug report, include KWin version, distribution, Wayland session type, install method, relevant setting values and which step failed. Omit private chat content, personal paths and unrelated logs.
