const fs=require('fs'),assert=require('assert/strict');
const model=Function(fs.readFileSync('index.html','utf8').split('<script>')[1].split('let t=')[0]+';return model')();
const c=fs.readFileSync('main.c','utf8').split('void advance(void)')[1].split('void timer0')[0].replace('unsigned char lamps(void)','function lamps()').replace('unsigned char green','let green');
const next=Function('let phase=0,remain=25;function advance()'+c+';return ()=>{let v=[remain,lamps()];advance();return v}')();
for(let i=0;i<500;i++){
 const t=i%50,{left,colors}=model(t),[n,b]=next();
 assert.equal(n,left);assert.equal(n,25-t%25);
 const mask=(~b)&63;
 assert.equal(mask,colors.reduce((v,x,k)=>x===3?v:v|(1<<(3*k+2-x)),0));
 assert.equal(mask,t<25?[33,32,34][n<=3?2:n<=8&&n%2===0?1:0]:[12,4,20][n<=3?2:n<=8&&n%2===0?1:0]);
 assert.notEqual(mask&9,9);
}
console.log('PASS 500 states / 10 cycles');

