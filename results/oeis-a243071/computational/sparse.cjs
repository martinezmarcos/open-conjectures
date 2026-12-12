'use strict';
const p=[0],w=[0,0],inv=[0,0];
for(let n=2;p.length<=16384;n++){
  let prime=true;
  for(let j=1;j<p.length&&p[j]*p[j]<=n;j++)if(n%p[j]===0){prime=false;break}
  if(!prime)continue;
  p.push(n);
  if(n===2)continue;
  w.push((BigInt(n)**64n).toString(2).length-65);
  let t=1;for(let j=0;j<5;j++)t=Math.imul(t,2-Math.imul(t,n));
  if(Math.imul(t,n)!==1)throw Error(n);
  inv.push(t);
}
function run(r,N){
  const B=64*(N-1),mask=(1<<(r===2?23:16))-1;
  const bucket=new Int32Array(mask+1);
  let count=0;
  for(let k=45;k<=N;k++)count+=Math.floor((64*(k-1)-1)/w[k]);
  const keys=new Int32Array(count+1),next=new Int32Array(count+1),
    ks=new Uint16Array(count+1),bs=new Uint16Array(count+1);
  let m=0,lookups=0,matches=0,balanced=0,hits=[];
  for(let k=45;k<=N;k++){
    let v=1;
    for(let b=1;b*w[k]<64*(k-1);b++){
      v=Math.imul(v,p[k]);let h=v&mask;
      m++;keys[m]=v;ks[m]=k;bs[m]=b;next[m]=bucket[h];bucket[h]=m;
    }
  }
  if(count!==m)throw Error('capacity');
  function query(key,i,a,j,c,cost){
    lookups++;
    for(let t=bucket[key&mask];t;t=next[t]){
      const k=ks[t],b=bs[t];
      if(keys[t]!==key||k<=i||k<=j)continue;
      matches++;
      const W=cost+b*w[k];
      if(W>=64*(k-1)||W+a+b+c<=64*(k-2))continue;
      balanced++;
      let n=BigInt(p[i])**BigInt(a)*BigInt(p[k])**BigInt(b);
      if(j)n*=BigInt(p[j])**BigInt(c);
      let A=1n+(1n<<BigInt(b));
      for(let h=k-1;h>=2;h--)A=1n+(A<<BigInt(1+(h===i?a:h===j?c:0)));
      if(n===A)hits.push(n.toString());
    }
  }
  for(let i=2;i<=N-r+1;i++){
    let u=1,l=i>32?0:1<<(i-1),s=l;
    for(let a=1;a*w[i]<B;a++){
      u=Math.imul(u,inv[i]);s<<=1;
      let low=(l-1-s)|0;
      if(r===2){query(Math.imul(low,u),i,a,0,0,a*w[i]);continue}
      for(let j=i+1;j<N;j++){
        let v=u,h=j-1+a>=32?0:1<<(j-1+a),z=h;
        for(let c=1;a*w[i]+c*w[j]<B;c++){
          v=Math.imul(v,inv[j]);z<<=1;
          query(Math.imul(low+h-z,v),i,a,j,c,a*w[i]+c*w[j]);
        }
      }
    }
  }
  console.log({r,N,lastPrime:p[N],count,lookups,matches,balanced,hits});
}
// Verify the sparse identity from its bit positions, including at small K.
let tests=0;
for(let K=3;K<=15;K++)for(let i=2;i<K;i++)for(let j=i;j<K;j++)
for(let a=1;a<=4;a++)for(let c=j===i?0:1;c<=(j===i?0:4);c++)for(let b=1;b<=4;b++){
  let word=1n,pos=0;
  for(let h=2;h<=K;h++){
    pos+=h===K?b:1+(h===i?a:h===j?c:0);
    word+=1n<<BigInt(pos);
  }
  const T=h=>1n<<BigInt(h);
  if(word!==T(K-2+a+c)*(2n+T(b))-1n-T(i-1)*(T(a)-1n)-T(j-1+a)*(T(c)-1n))throw Error('identity');
  tests++;
}
console.log({tests});
run(2,16384);
run(3,512);
