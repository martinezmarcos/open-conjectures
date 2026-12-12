// Exact dynamic program for the tree invariant on digit-restricted sets.
// A deleted bit is forced to 0. Bit 0 is least significant.
'use strict';
const assert = require('node:assert/strict');
function gcd(a,b){while(b)[a,b]=[b,a%b];return a}
function solve(h,j,K,deleted){
  let num=0n,den=1n;
  for(let i=1n;i<=BigInt(h);i++){
    let d=(1n<<i)*i;num=num*d+den;den*=d;
    const g=gcd(num,den);num/=g;den/=g;
  }
  const Z=Array.from({length:h+1},(_,w)=>Number(BigInt(w)*num/den)-1);
  const lower=Math.ceil(h/(K*(j+2)**2));
  const budget=h*h*j*j;
  const cap=Array.from({length:h+1},(_,l)=>1n<<BigInt(deleted.filter(b=>b>=l).length));
  const cache=new Map();
  // F is the least remaining collision cost for a free upper endpoint u.
  function F(u,b) {
    const key=u*(budget+1)+b;
    if(cache.has(key))return cache.get(key);
    let best={n:cap[0],d:1n,cuts:[]};
    for(let l=lower;l<u;l++){
      const z=Z[u-l];if(z<2)continue;
      const charge=Math.ceil(h*h*(z+4)/(z*z)); if(charge>b)continue;
      const child=F(l,b-charge);
      const d=BigInt(z*z)*child.d,n=cap[l]*d+BigInt(z+2)*child.n;
      if(n*best.d<best.n*d)best={n,d,cuts:[l,...child.cuts]};
    }
    cache.set(key,best);return best;
  }
  const result=F(h-6,budget);
  return {pass:result.n<=BigInt(K)*result.d,cuts:result.cuts,
    cost:Number(result.n*10000n/result.d)/10000};
}
const h=96,K=8,run=(a,n)=>Array.from({length:n},(_,i)=>a+i);
const shapes={fine:run(0,12),split:[...run(0,6),...run(42,6)],
  middle:run(36,12),high:run(72,12),top:run(84,12)};
for(const [name,deleted] of Object.entries(shapes)){
  for(const j of [1,2,3]){
    const {cost,cuts,pass}=solve(h,j,K,deleted);
    console.log(name,j,pass?'pass':'fail',cost.toFixed(4),cuts.join(',')||'-');
  }
}
for(let j=1;j<=3;j++){
  // Acceptance is monotone in the position of a band of missing digits.
  let lo=-1,hi=85;
  while(hi-lo>1){
    const mid=(lo+hi)>>1;
    if(solve(h,j,K,run(mid,12)).pass)lo=mid;else hi=mid;
  }
  assert.equal(lo,39);
  console.log('moving band',j,'accepted',lo+1,'last',lo);
}