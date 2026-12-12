// node results/erdos892/computational/scripts/peak-overlap.cjs
'use strict';
const assert=require('node:assert/strict');
const bands=[[3,5,7],[11,13,17],[19,23,29]];
const primes=bands.flat(), sum=a=>a.reduce((s,x)=>s+x,0);
const Z=bands.map(b=>sum(b.map(p=>1/p))), W=1/Z.reduce((a,b)=>a*b);
const Q=bands.reduce((a,b)=>a.flatMap(x=>b.map(p=>x*p)),[1]);
function gcd(a,b){while(b)[a,b]=[b,a%b];return a}
function omega(a){let n=0; for(const p of primes)while(a%p===0){n++;a/=p}return n}
function shell(a){return a>1?32-Math.clz32(a-1):0}
let worst=0, cases=0, pairs=0;
const seen=new Set();
for(let mask=1;mask<16;mask++){
  const S=s=>s>=3&&s<=6&&((mask>>(s-3))&1);
  const counts=new Map();
  for(let a=5;a<=64;a++)if(S(shell(a)))for(const q of Q){
    const b=a*q;counts.set(b,(counts.get(b)||0)+1)
  }
  for(const v of [0,0.1,0.45]){
    let direct=0,expanded=0;
    for(const [b,n] of counts)direct+=n*n*W*W*Math.exp(-v*omega(b))/b;
    for(const q of Q)for(const t of Q){
      const d=gcd(q,t),l=q*t/d;
      seen.add(omega(d));pairs++;
      for(let a=1;a*l<=64*Math.min(q,t);a++){
        const b=a*l;
        if(!S(shell(b/q))||!S(shell(b/t)))continue;
        const x=W*W*Math.exp(-v*(6-omega(d)+omega(a)))/b;
        expanded+=x;
      }
    }
    worst=Math.max(worst,Math.abs(direct-expanded)/direct);
    assert.ok(Math.abs(direct-expanded)<1e-11*direct);cases++;
  }
}
assert.equal(seen.size,4);
console.log({cases,pairs,shared:[...seen].sort(),worst});
const ln2=Math.LN2;
for(const beta of [0.6,Math.SQRT1_2,0.8]){
  const vals=[];
  for(const r of [16,64,256,1024,4096]){
    // L = 2^r log 2. Evaluate without constructing H = exp(L).
    const logL=r*ln2+Math.log(ln2),lambda=2*beta*Math.sqrt(Math.log(logL));
    const ratio=lambda**2/(2*Math.log(r));
    vals.push(ratio.toFixed(6));
    if(r===4096)assert.ok(Math.abs(ratio-2*beta**2)<0.07);
  }
  console.log('beta',beta,'lambda^2/(2 log r)',vals.join(' '));
}

