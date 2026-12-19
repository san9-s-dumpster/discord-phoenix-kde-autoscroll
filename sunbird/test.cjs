const assert = require("node:assert/strict");
let schema, off, values, snapshot;
global.phoenix = {
 settings:{define(s){schema=s;values=Object.fromEntries(Object.entries(s).map(([k,v])=>[k,v.default]));return values;}},
 storage:{set(k,v){assert.equal(k,"scroll");snapshot=v;}},
 onUnload(f){off=f;}
};
require("./phoenix-scroll.js");
assert.equal(snapshot.active,true);
assert.equal(snapshot.dead,10);
schema.speed.onChange(0.5);
assert.equal(snapshot.speed,0.5);
values.speed=0.5;
schema.maximum.onChange(999999);
assert.equal(snapshot.maximum,8000);
schema.marker.onChange(false);
assert.equal(snapshot.marker,false);
values.marker=false;
schema.apply.onPress();
console.log(JSON.stringify({scroll:snapshot}));
off();
assert.equal(snapshot.active,false);
