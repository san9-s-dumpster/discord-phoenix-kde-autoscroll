#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
app="$HOME/.local/lib/sunbird-scroll"
unit="$HOME/.config/systemd/user"
ini="$HOME/.config/phoenixscroll.ini"
case "${1:-install}" in
install)
    test -f /usr/lib/qt6/plugins/kwin/plugins/PhoenixScroll.so || { echo "Install PhoenixScroll for KWin first."; exit 1; }
    [[ ${XDG_DATA_HOME:-$HOME/.local/share} == "$HOME/.local/share" && ${XDG_CONFIG_HOME:-$HOME/.config} == "$HOME/.config" ]] || { echo "Custom XDG directories require editing the unit paths."; exit 1; }
    mkdir -p "$app" "$unit"
    if [[ ! -e "$app/original" && ! -e "$app/no-original" ]]; then
        if [[ -f $ini ]]; then cp "$ini" "$app/original"; else touch "$app/no-original"; fi
    fi
    install -m644 bridge.py "$app/"
    install -m644 sunbird-scroll.{service,path} "$unit/"
    systemctl --user daemon-reload
    systemctl --user enable --now sunbird-scroll.path
    systemctl --user start sunbird-scroll.service
    echo "Now install phoenix-scroll.js in Discord Settings > Sunbird > Plugins > + File."
    ;;
remove)
    systemctl --user disable --now sunbird-scroll.path
    systemctl --user stop sunbird-scroll.service
    if [[ -f "$app/original" ]]; then cp "$app/original" "$ini"
    elif [[ -f "$app/no-original" ]]; then rm -f "$ini"; fi
    rm -f "$unit"/sunbird-scroll.{service,path} "$app"/{original,no-original,bridge.py}
    systemctl --user daemon-reload
    echo "Remove phoenix-scroll from Sunbird. Log out and back in to restore the previous KWin session behavior."
    ;;
*) echo 'Usage: bash setup.sh [install|remove]'; exit 2 ;;
esac
