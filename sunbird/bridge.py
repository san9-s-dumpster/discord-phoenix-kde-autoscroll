"""Apply one Sunbird settings snapshot. No persistent process, sockets or input access."""
import configparser
import io
import json
import math
import os
from pathlib import Path
import subprocess
import tempfile
import time

home = Path.home()
source = Path(os.getenv("XDG_DATA_HOME") or home/".local/share")/"discord-phoenix/sunbird/storage/phoenix-scroll.json"
target = Path(os.getenv("XDG_CONFIG_HOME") or home/".config")/"phoenixscroll.ini"

def validate(data):
    s = data["scroll"]
    if s["schema"] != 1 or type(s["active"]) != bool or type(s["marker"]) != bool:
        raise ValueError("Invalid Sunbird settings")
    def num(key, low, high):
        x = s[key]
        if type(x) not in (int,float) or not math.isfinite(x) or not low <= x <= high:
            raise ValueError(key)
        return str(x)
    return s["active"], dict(Speed=num("speed",.05,5), DeadZone=num("dead",2,60),
                             MaxSpeed=num("maximum",100,8000), Marker=str(s["marker"]).lower())

def dbus(method):
    cmd = ["/usr/bin/qdbus6","org.kde.KWin","/Plugins","org.kde.KWin.Plugins."+method]
    if method != "LoadedPlugins":
        cmd.append("PhoenixScroll")
    return subprocess.check_output(cmd,text=True,timeout=6).strip().splitlines()

def update(path, values):
    if path.is_symlink():
        raise ValueError("Refusing to overwrite a symlink")
    c = configparser.ConfigParser(interpolation=None)
    c.optionxform = str
    if path.exists():
        c.read_string(path.read_text())
    if not c.has_section("General"):
        c.add_section("General")
    if all(c["General"].get(k)==v for k,v in values.items()):
        return False
    c["General"].update(values)
    out = io.StringIO()
    c.write(out,space_around_delimiters=False)
    with tempfile.NamedTemporaryFile(mode="w",dir=path.parent,delete=False) as temp:
        temp.write(out.getvalue())
    os.replace(temp.name,path)
    return True

def apply(src, dest, call=dbus):
    if not src.is_file():
        return
    with src.open() as f:
        enabled, values = validate(json.loads(f.read(65536)))
    loaded = "PhoenixScroll" in call("LoadedPlugins")
    changed = enabled and update(dest,values)
    if loaded and (changed or not enabled):
        call("UnloadPlugin")
        loaded = False
    if enabled and not loaded:
        if "true" not in call("LoadPlugin"):
            raise RuntimeError("KWin could not load PhoenixScroll. Check the installed KWin plugin version.")
    print("Discord Phoenix KDE Autoscroll enabled" if enabled else "Discord Phoenix KDE Autoscroll disabled")

if __name__=="__main__":
    time.sleep(.35)
    apply(source,target)
