// @description Windows-style middle-click autoscroll using Discord Phoenix KDE Autoscroll. Requires the local bridge.
// @version 1.0.0
// @author Alexandru Scurtu
// @platform linux-x86_64

(() => {
  let prefs;
  const clamp = (v, min, max, fallback) =>
    Number.isFinite(v) ? Math.min(max, Math.max(min, v)) : fallback;

  function publish(change = {}) {
    if (!prefs) return;
    const values = {
      active: prefs.active, speed: prefs.speed, dead: prefs.dead,
      maximum: prefs.maximum, marker: prefs.marker, ...change
    };
    phoenix.storage.set("scroll", {
      schema: 1, updated: Date.now(), active: values.active === true,
      speed: clamp(values.speed, 0.05, 5, 1),
      dead: Math.round(clamp(values.dead, 2, 60, 10)),
      maximum: Math.round(clamp(values.maximum, 100, 8000, 3200)),
      marker: values.marker === true
    });
  }
  prefs = phoenix.settings.define({
    active: {type:"switch", title:"Middle-click autoscroll", default:true,
      description:"Click the wheel in a focused Phoenix window. Move up or down. Escape stops scrolling.",
      onChange: active => publish({active})},
    speed: {type:"number", title:"Speed multiplier", default:1,
      description:"0.05–5. Try 0.5 for slower scrolling.",
      onChange: speed => publish({speed})},
    dead: {type:"number", title:"Pause radius (vertical pixels)", default:10,
      description:"2–60. Movement within this distance pauses scrolling.",
      onChange: dead => publish({dead})},
    maximum: {type:"number", title:"Maximum scroll units per second", default:3200,
      description:"100–8000. Limits speed far from the origin.",
      onChange: maximum => publish({maximum})},
    marker: {type:"switch", title:"Show origin marker", default:true,
      onChange: marker => publish({marker})},
    apply: {type:"button", title:"Reapply settings", description:"Requires the Discord Phoenix KDE Autoscroll KWin plugin and the local bridge.",
      onPress: () => publish()}
  });
  publish();
  phoenix.onUnload(() => publish({active:false}));
})();
