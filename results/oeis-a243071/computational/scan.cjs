'use strict';
const p=[0];
for(let i=2;p.length<=64;i++)if(!p.slice(1).some(q=>i%q===0))p.push(i);
const memo=[null,0n,1n];
function rec(n){
  if(memo[n]!=null)return memo[n];
  if(n%2===0)return memo[n]=2n*rec(n/2);
  let t=n,m=1;
  for(let i=2;t>1;i++)while(t%p[i]===0){t/=p[i];m*=p[i-1]}
  return memo[n]=1n+2n*rec(m);
}
function closed(n){
  let t=n,e=[],i=1;
  for(;t>1;i++){
    e[i]=0;while(t%p[i]===0){t/=p[i];e[i]++}
  }
  if(n===1)return 0n;
  if(i===2)return 1n<<BigInt(e[1]-1);
  let a=1n+(1n<<BigInt(e[i-1]));
  for(let j=i-2;j>=2;j--)a=1n+(a<<BigInt(1+e[j]));
  return a<<BigInt(e[1]);
}
for(let n=1;n<=p[64];n++)if(rec(n)!==closed(n))throw Error(n);
console.log('recursion agrees 1..'+p[64],...[3,9,15,25].map(n=>n+'->'+rec(n)));
const pc=new Uint8Array(65536);
for(let i=1;i<65536;i++)pc[i]=pc[i>>1]+(i&1);
let tested=0,div=0,smooth=0,size=0,hits=[];
for(let n=3;n<2**32;n+=2){
  tested++;
  let k=pc[n&65535]+pc[n>>>16];
  if(n%p[k])continue;
  div++;
  let t=n,om=0;
  for(let i=k;i>=2&&t>1;i--)while(t%p[i]===0){t/=p[i];om++}
  if(t!==1)continue;
  smooth++;
  if(32-Math.clz32(n)!==k-1+om)continue;
  size++;
  if(closed(n)===BigInt(n))hits.push(n);
}
console.log({tested,div,smooth,size,hits});
