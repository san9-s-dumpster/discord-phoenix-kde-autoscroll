import json, tempfile, subprocess
from pathlib import Path
from bridge import apply
log=[]
def mock(method):
    log.append(method)
    return ["PhoenixScroll"] if method=="LoadedPlugins" else ["true"]
with tempfile.TemporaryDirectory() as root:
    src=Path(root)/"phoenix-scroll.json"
    dest=Path(root)/"phoenixscroll.ini"
    apply(src,dest,mock)
    assert not log
    src.write_bytes(subprocess.check_output(["node","test.cjs"]))
    dest.write_text("[General]\nExtra=kept\n")
    apply(src,dest,mock)
    assert log==["LoadedPlugins","UnloadPlugin","LoadPlugin"]
    assert all(v in dest.read_text() for v in ("Speed=0.5","Marker=false","Extra=kept","DeadZone=10","MaxSpeed=3200"))
    log.clear()
    apply(src,dest,mock)
    assert log==["LoadedPlugins"]
    d=json.loads(src.read_text())
    d["scroll"]["active"]=False
    src.write_text(json.dumps(d))
    log.clear()
    apply(src,dest,mock)
    assert log==["LoadedPlugins","UnloadPlugin"]
    log.clear()
    d["scroll"]["speed"]="bad"
    src.write_text(json.dumps(d))
    try: apply(src,dest,mock)
    except ValueError: pass
    else: raise AssertionError("Invalid input accepted")
    assert not log
    print("Mocked Sunbird and KWin checks passed")
