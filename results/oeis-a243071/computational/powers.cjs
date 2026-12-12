'use strict';
// Supply certificates using prime divisors l<=10^6 of 2^d-1.
const M=1000000,c=new Uint8Array(M+1);
for(let i=2;i*i<=M;i++)if(!c[i])for(let j=i*i;j<=M;j+=i)c[j]=1;
function pow(x,n,m){let z=1;while(n){if(n&1)z=z*x%m;x=x*x%m;n>>=1}return z}
for(let d=2;d<=251;d++)if(!c[d]){
  let S=Array.from({length:d},(_,i)=>i),f=[];
  for(let l=1+d;l<=M&&S.length;l+=d){
    if(c[l]||pow(2,d,l)!==1)continue;
    f.push(l);
    S=S.filter(i=>{
      const z=(3*pow(2,i,l)+l-1)%l;
      return !z||pow(z,(l-1)/d,l)===1;
    });
  }
  console.log(d,JSON.stringify(f),S.length, S.length===d?'all':JSON.stringify(S));
}
