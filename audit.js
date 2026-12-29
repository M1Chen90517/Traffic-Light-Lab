'use strict';
// Input is the low six P3 bits, active low, at seconds 0..49.
function audit(samples){
 if(samples.length!==50)throw Error('需要 50 个采样值');
 const issues=[];
 samples.forEach((v,t)=>{
  if(!Number.isInteger(v)||v<0||v>63)throw Error('第 '+(t+1)+' 个值超出六位范围');
  const mask=63^v,a=mask&7,b=mask>>3;
  const add=message=>issues.push({t,message});
  if((a&(a-1))||(b&(b-1)))add('同向多灯同时亮');
  if((a&1)&&(b&1))add('双向绿灯');
  if((a&3)&&b!==4||(b&3)&&a!==4)add('对向未单独亮红灯');
  const own=t<25?a:b,other=t<25?b:a,sec=t%25;
  if(other!==4)add('非当前方向红灯状态不符');
  if(sec>=22){if(own!==2)add('换向前黄灯不足或灯色错误')}
  else if([17,19,21].includes(sec)){if(own!==0)add('绿闪灭灯时刻错误')}
  else if(own!==1)add('应显示单独绿灯');
 });
 return issues;
}
if(typeof module!=='undefined')module.exports=audit;
