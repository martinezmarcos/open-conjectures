'use strict';
const fs=require('node:fs');
const N=100000000, B=10000000;
const sp=new Uint16Array(N/2); // odd composites have least prime <= 10000
for(let p=3;p*p<=N;p+=2) if(!sp[p>>1])
  for(let t=p*p;t<=N;t+=2*p) if(!sp[t>>1]) sp[t>>1]=p;
function least(x){
  if(x%2===0)return 2;
  if(x<=N)return sp[x>>1]||x;
  for(let d=3;d*d<=x;d+=2)if(x%d===0)return d;
  return x;
}
function bigOmega(x){let j=0;while(x>1){x/=least(x);j++}return j}
function check(ok,n){if(!ok)throw Error('failure at '+n)}
const F=[[1n,1n]];
for(let p=2;F.length<=1001;p++){
  if(least(p)!==p)continue;
  const [u,v]=F.at(-1),j=F.length-1;
  F.push([u*BigInt(p),v*BigInt(p-1)]);
  if(j>=2)check(F.at(-1)[0]<(F.at(-1)[1]<<BigInt(j)),j);
}
console.log('Lemma 4 strict 2..1000 OK');
const hits=[],near=[],prefix=[];
let pairs=0,maxS=0,top=[0,1];
const stats={};
function gap(key,n,s,m){
  let g=s-m*n, r=stats[key]??={count:0,min:null,abs:null};
  r.count++;
  for(let k of ['min','abs']){
    let x=k==='abs'?Math.abs(g):g,b=r[k];
    if(!b||BigInt(x)*BigInt(b.n)<BigInt(b.x)*BigInt(n))r[k]={x,n,s,m};
  }
}
for(let n=2;n<=N;n++){
  let s=1,w=0,e=0,base=0;
  for(let t=n;t>1;){
    let q=least(t),h=1;
    e=0;base=q;w++;
    do{h=h*q+1;t/=q;e++}while(t%q===0);
    s*=h;
  }
  if(s>maxS)maxS=s;
  // A divisor fails iff one of its prime-power components fails.
  let a=s;
  for(let t=s;t>1;){
    let q=least(t),power=1;
    if(q>=a)break;
    do{
      power*=q;t/=q;
      if(n%power!==0 && power<a)a=power;
    }while(t%q===0);
  }
  if(n<=10000){
    let sum=0;
    for(let d=1;d<=n;d++)if(n%d===0)sum+=d;
    let d=1;while(sum%d!==0||n%d===0)d++;
    check(sum===s&&d===a,n);
  }
  if(n<=33)prefix.push(a);
  const prime=least(s)===s;
  let rep=0;
  if(w===1&&e%2===0){
    let power=1;for(let i=0;i<=e;i++)power*=base;
    rep=(power-1)/(base-1);
  }
  const shape=n===2||(w===1&&e%2===0&&least(e+1)===e+1&&
      least(rep)===rep);
  check((a<=n||a===s)&&((a>n)===prime)&&prime===shape&&
        ((a===2)===(n%2===1&&!Number.isInteger(Math.sqrt(n)))),n);
  if(a>n)hits.push([n,a]);
  if(n>B||10*a<=n)continue;
  let M=s/a;
  if(a!==s){
    near.push([n,a,s,M]);
    if(a*top[1]>n*top[0]){top=[a,n]}
  }
  gap('tenth',n,s,M);
  if(2*a>n){
    gap('half',n,s,M);
    for(let d=1;d<=M;d++)if(M%d===0)gap('halfDivisors',n,s,d);
  }
  if(a>n){
    gap('above',n,s,M);
    for(let m=1;m<=M;m++)if(M%m===0){
      let [u,v]=F[w],[x,y]=F[bigOmega(m)+1];
      check(m*n<s&&BigInt(s)*v<BigInt(n)*u&&u*y<=v*x,n);
      pairs++;
    }
  }
}
function csv(name,header,rows){
  fs.writeFileSync(name,header+'\n'+rows.map(row=>row.join(',')).join('\n')+'\n')
}
csv('hits.csv','n,a',hits);
csv('near.csv','n,a,sigma,M',near);
console.log('2..'+N+' theorem, both equivalences, parity OK. max sigma',maxS);
console.log('direct check through 10000 OK. prefix',prefix.join(','));
console.log('through 10000',hits.filter(([n])=>n<=10000).map(r=>r[0]).join(','));
for(let bound of [B,2*B,N])console.log('hits through',bound,hits.filter(([n])=>n<=bound).length);
console.log('through',B,'chain pairs OK',pairs,'near',near.length,'largest near ratio',top.join('/'));
console.log(JSON.stringify(stats,null,2));

