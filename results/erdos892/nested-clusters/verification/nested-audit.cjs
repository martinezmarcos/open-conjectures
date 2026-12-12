// Node 22, no packages. Run from repository root.
'use strict';
const assert = require('node:assert/strict');
console.log(process.version,process.platform,process.arch);
// Sufficient bounds for every later r, using only integer arithmetic.
for(const [u,v,d] of [[1,1,2],[7,2,10],[2,7,10],[1,1,100],[9,5,1]]){
  let r=8n;
  while(32n*BigInt(u+v)**2n*r**3n>BigInt(d)**2n*2n**r ||
        BigInt(u)**2n*2n**(r-1n)<4n*BigInt(d)**2n) r++;
  console.log('A,B =',u+'/'+d,v+'/'+d,'geometry bound r >=',String(r));
}
// Deterministic Mulberry32.
let state=892042;
function random(){
  state=(state+0x6D2B79F5)>>>0;let t=state;
  t=Math.imul(t^(t>>>15),t|1);t^=t+Math.imul(t^(t>>>7),t|61);
  return ((t^(t>>>14))>>>0)/4294967296;
}
function solve(A,b){
  const a=A.map((row,i)=>[...row,b[i]]),n=b.length;
  for(let i=0;i<n;i++){
    let j=i;for(let k=i+1;k<n;k++)if(Math.abs(a[k][i])>Math.abs(a[j][i]))j=k;
    [a[i],a[j]]=[a[j],a[i]];
    const p=a[i][i];assert(Math.abs(p)>1e-10);
    for(let k=i;k<=n;k++)a[i][k]/=p;
    for(let j=0;j<n;j++)if(j!==i){
      const f=a[j][i];for(let k=i;k<=n;k++)a[j][k]-=f*a[i][k];
    }
  }
  return a.map(row=>row[n]);
}
// QP min sum u_i^2/dt_i with cumulative constraints. Enumerate active
// sets. Solve the Gram system for multipliers and require primal and
// dual feasibility. No majorant or slope test enters this routine.
function qp(t,d){
  const m=t.length-1;
  for(let mask=0;mask<(1<<m);mask++){
    const a=[];for(let i=1;i<=m;i++)if(mask&(1<<(i-1)))a.push(i);
    const mu=solve(a.map(i=>a.map(j=>Math.min(t[i],t[j]))),a.map(i=>d[i]));
    if(mu.some(v=>v< -1e-9))continue;
    let s=0,c=0;
    for(let i=1;i<=m;i++){
      const v=a.reduce((x,j,k)=>x+(i<=j?mu[k]:0),0);
      s+=v*(t[i]-t[i-1]);c+=v*v*(t[i]-t[i-1]);
      if(s<d[i]-1e-9)break;
      if(i===m)return c;
    }
  }
  throw Error('QP infeasible');
}
function majorant(t,d){
  let cost=0;
  for(let i=0;i<t.length-1;){
    let s=-1,j=i;
    for(let k=i+1;k<t.length;k++){
      let v=(d[k]-d[i])/(t[k]-t[i]);if(v>=s){s=v;j=k}
    }
    cost+=s*s*(t[j]-t[i]);i=j;
  }
  return cost;
}
let worst=0,count=0;
for(let m=1;m<=8;m++)for(let k=0;k<200;k++){
  let t=[0],d=[0];
  for(let i=1;i<=m;i++){
    t.push(t[i-1]+1+Math.floor(20*random()));d.push(d[i-1]+Math.floor(6*random())/10);
  }
  t=t.map(x=>x/t[m]);
  const a=qp(t,d),b=majorant(t,d);worst=Math.max(worst,Math.abs(a-b)/Math.max(1,a));count++;
}
assert(worst<1e-10);
console.log('QP cases',count,'max scaled error',worst);
function normal(){
  return Math.sqrt(-2*Math.log(1-random()))*Math.cos(2*Math.PI*random());
}
const n=250000;
for(const [t,d] of [[[0,.5,1],[0,.7,.9]],[[0,.5,1],[0,.2,.9]],[[0,.5,1],[0,.5,1]],[[0,.15,.55,1],[0,.4,.45,1.1]]]){
  const m=t.length-1,q2=qp(t,d),Q=Math.sqrt(q2);
  if(m===2){
    let A=d[1],B=d[2]-d[1];assert(Math.abs(q2-(A>B?2*(A*A+B*B):(A+B)**2))<1e-10)
  }
  for(const z of [.5,1,2]){
    let hits=0;
    for(let k=0;k<n;k++){
      let s=0,ok=true;
      for(let i=1;i<=m;i++){s+=Math.sqrt(t[i]-t[i-1])*normal();if(s<z*d[i])ok=false}
      hits+=Number(ok);
    }
    const upper=Math.exp(-z*z*q2/2);
    const lower=upper*Math.exp(-Math.sqrt(m)-m/2)/(Math.sqrt(2*Math.PI)*(1+z*Q))**m;
    const p=hits/n,se=Math.sqrt(p*(1-p)/n);
    console.log('d',d.slice(1).join(','),'z',z,'hits',hits,'lo,p,se,hi',...[lower,p,se,upper].map(x=>x.toPrecision(6)));
  }
}
