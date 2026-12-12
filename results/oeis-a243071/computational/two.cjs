'use strict';
// Two distinct primes, 45 <= K <= 2048. All congruences modulo 2^32.
const limit=2048,p=[0],inv=[0,0],w=[0,0];
for(let n=2;p.length<=limit;n++){
  let prime=true;
  for(let j=1;j<p.length&&p[j]*p[j]<=n;j++)if(n%p[j]===0){prime=false;break}
  if(!prime)continue;
  p.push(n);
  if(n===2)continue;
  let u=1;
  for(let j=0;j<5;j++)u=Math.imul(u,2-Math.imul(n,u));
  if(Math.imul(u,n)!==1)throw Error(n);
  inv.push(u);
  w.push((BigInt(n)**64n).toString(2).length-1-64);
}
const bucket=new Int32Array(65536),next=new Int32Array(limit+1),power=new Int32Array(limit+1);
const hits=[];
let lookups=0,matches=0,valid=0;
for(let K=45;K<=limit;K++){
  const bound=64*(K-1),P=p[K];
  bucket.fill(0);
  let u=1;
  for(let b=1;b*w[K]<bound;b++){
    u=Math.imul(u,P);
    power[b]=u;
    let h=u&65535;
    next[b]=bucket[h];bucket[h]=b;
  }
  for(let i=2;i<K;i++){
    let t=1,L=i>32?0:1<<(i-1),shift=L;
    for(let a=1;a*w[i]+w[K]<bound;a++){
      t=Math.imul(t,inv[i]);
      shift<<=1;
      const key=Math.imul(t,L-1-shift);
      lookups++;
      for(let b=bucket[key&65535];b;b=next[b]){
        if(power[b]!==key)continue;
        matches++;
        if(a*w[i]+b*w[K]>=bound||a*(w[i]+1)+b*(w[K]+1)<=bound-64)continue;
        valid++;
        const n=BigInt(p[i])**BigInt(a)*BigInt(P)**BigInt(b);
        const A=(1n<<BigInt(K-2+a))*(2n+(1n<<BigInt(b)))-(1n<<BigInt(i-1))*((1n<<BigInt(a))-1n)-1n;
        if(n===A)hits.push([K,i,a,b]);
      }
    }
  }
  if(K%256===0)console.log({K,P,lookups,matches,valid,hits});
}

