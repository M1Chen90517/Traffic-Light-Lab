const audit=require('./audit'),assert=require('node:assert/strict'),fs=require('fs');
const model=Function(fs.readFileSync('index.html','utf8').split('<script>')[1].split('let t=')[0]+';return model')();
const ref=Array.from({length:50},(_,t)=>63^model(t).colors.reduce((m,c,k)=>c===3?m:m|1<<(3*k+2-c),0));
assert.deepEqual(audit(ref),[]);
let count=0;
for(let t=0;t<50;t++)for(let v=0;v<64;v++){
 if(v===ref[t])continue;
 const copy=ref.slice();copy[t]=v;
 assert.deepEqual([...new Set(audit(copy).map(x=>x.t))],[t]);count++;
}
assert(audit(Array(50).fill(54)).some(x=>x.message==='双向绿灯'));
assert.throws(()=>audit([]));assert.throws(()=>audit(Array(50).fill(64)));
console.log('PASS reference and',count,'single-second deviations');
