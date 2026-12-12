// Exact minimum spans for finite reflected prefixes, using integer arithmetic.
'use strict';
const assert=require('node:assert/strict');
const H=[4n,16n,256n,65536n], D=[2n,4n,8n,64n];
const packet=[],plus=[],minus=[];
function spans(xs,cap) {
  const best=Array(xs.length+1).fill(cap+1n);
  for(let i=0;i<xs.length;i++) for(let j=i;j<xs.length;j++){
    const w=xs[j]-xs[i]+1n;
    if(w>cap)break;
    if(w<best[j-i+1])best[j-i+1]=w;
  }
  return best;
}
for(let i=0;i<H.length;i++){
  const t=H[i]**4n;
  for(let x=H[i];x<2n*H[i];x+=D[i])packet.push(x);
  plus.push(...packet.map(x=>t+x));
  minus.push(...packet.slice().reverse().map(x=>t-x));
  const cap=t/2n;
  const left=spans(plus,cap),right=spans(minus,cap);
  assert.deepEqual(left,right);
  assert.equal(left[packet.length],packet.at(-1)-packet[0]+1n);
  console.log('prefix',i+1,'points',plus.length,'lengths 1 through',String(cap),
    'max count',packet.length,'equal');
}
// Check the shell lcm expansion with a top prime and two lower bands.
const bands=[[2,3],[5,7],[11,13,17,19,23]];
const products=bands.reduce((a,b)=>a.flatMap(x=>b.map(p=>x*p)),[1]);
function gcd(x,y){while(y)[x,y]=[y,x%y];return x}
function ok(m,mask){return m>=5&&m<=64&&(mask>>(31-Math.clz32(m-1)-2)&1)}
let cases=0,worst=0;
for(let mask=1;mask<16;mask++)for(let t=11;t<=16;t++){
  let direct=0,expanded=0;
  for(let b=(1<<(t-1))+1;b<=1<<t;b++){
    let c=0;
    for(const q of products)if(b%q===0&&ok(b/q,mask))c++;
    direct+=c*c/b;
  }
  for(const x of products)for(const y of products){
    const l=x*y/gcd(x,y);
    for(let b=l*(1+Math.floor((1<<(t-1))/l));b<=1<<t;b+=l)
      if(ok(b/x,mask)&&ok(b/y,mask))expanded+=1/b;
  }
  const err=Math.abs(direct-expanded)/Math.max(direct,1e-30);
  assert.ok(err<1e-11);worst=Math.max(worst,err);cases++;
}
console.log({cases,worst});


// Moving ranges i <= r <= 2i with H_r=2^(2^r) and the steps in Section 5.
const xPlus=[],xMinus=[];
for(let i=1;i<=2;i++){
  const points=[],steps=[],t=H[2*i-1]**8n;
  for(let r=i;r<=2*i;r++){
    const h=H[r-1],L=Math.log(Number(h)),d=BigInt(Math.ceil(Math.exp(Math.sqrt(L)*Math.log(L))));
    steps.push(Number(d));
    for(let k=0n;k<h;k+=d)points.push(h+k);
  }
  xPlus.push(...points.map(x=>t+x));xMinus.push(...points.slice().reverse().map(x=>t-x));
  assert.deepEqual(spans(xPlus,t/2n),spans(xMinus,t/2n));
  console.log('moving',i,'steps',steps,'points',xPlus.length,'lengths 1 through',String(t/2n),'equal');
}

