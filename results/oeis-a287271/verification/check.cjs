'use strict';
const assert = require('node:assert/strict');
const N=200, fac=[1n], C=[[1n]];
for(let n=1;n<=N+1;n++){
  fac.push(fac[n-1]*BigInt(n));
  C.push(Array.from({length:n+1},(_,i)=>i===0||i===n?1n:C[n-1][i-1]+C[n-1][i]));
}
const D=fac[N+1];
function div(x,y){assert.equal(x%y,0n);return x/y}
function sign(x){return x>0n?1:x<0n?-1:0}
// Scaled Bernstein ordinates for P(t), then exact midpoint subdivision.
function descartes(p){
  const n=p.length-1, b=[];
  for(let i=0;i<=n;i++){
    let v=0n;
    for(let j=0;j<=i;j++) v+=p[j]*C[i][j]*fac[j]*fac[n-j];
    b.push(v);
  }
  return split(b);
}
function split(b){
  let last=0,v=0;
  for(const x of b) if(x){if(last*sign(x)<0)v++; last=sign(x)}
  if(v<2)return v;
  const n=b.length-1,L=[],R=[];
  for(let i=0;i<=n;i++){
    L.push(b[0]<<BigInt(n-i)); R.push(b[n-i]<<BigInt(n-i));
    for(let j=0;j<n-i;j++)b[j]+=b[j+1];
  }
  return split(L)+split(R.reverse())+Number(b[0]===0n);
}
// Interval Horner on [a/h,b/h] within [0,1]. Round out to integers.
function bounds(p,a,b,h){
  let l=p.at(-1),u=l;
  for(let i=p.length-2;i>=0;i--){
    const x=l*(l<0n?b:a), y=u*(u<0n?a:b);
    l=p[i]+(x<0n?x-h+1n:x)/h;
    u=p[i]+(y>0n?y+h-1n:y)/h;
  }
  return [l,u];
}
function point(p,a,h){
  const [l,u]=bounds(p,a,a,h);
  if(l>0n||u<0n)return sign(l);
  let s=p.at(-1),d=1n;
  for(let i=p.length-2;i>=0;i--){d*=h;s=s*a+p[i]*d}
  return sign(s);
}
function count(p){
  const dp=p.slice(1).map((x,i)=>x*BigInt(i+1));
  function walk(a,b,h){
    const [l,u]=bounds(p,a,b,h);
    if(l>0n||u<0n)return 0;
    const [m,M]=bounds(dp,a,b,h);
    if(m>0n||M<0n)return Number(point(p,a,h)*point(p,b,h)<0);
    return walk(2n*a,a+b,2n*h)+walk(a+b,2n*b,2n*h)+Number(point(p,a+b,2n*h)===0);
  }
  return walk(0n,1n,1n);
}
const nums=[D], rows=[];
let q=[D];
for(let n=0;n<=N;n++){
  // First construction from the exponential generating function.
  if(n)nums.push(div(-nums.reduce((s,x,i)=>s+C[n+1][i]*x,0n),BigInt(n+1)));
  const p=C[n].map((x,i)=>x*nums[n-i]);
  const neg=descartes(p.map((x,i)=>i%2?-x:x)), pos=descartes(p.slice());
  const zero=Number(p[0]===0n);
  // Second construction by integration with zero mean.
  if(n){
    q=[0n,...q.map((x,i)=>div(BigInt(n)*x,BigInt(i+1)))];
    q[0]=-q.reduce((s,x,i)=>s+div(x,BigInt(i+1)),0n);
  }
  const left=q.slice();
  if(n)left[n-1]+=BigInt(n)*D; // B_n(1+t)
  const second=[count(left),Number(q[0]===0n),count(q)];
  assert.deepEqual(second,[neg,zero,pos]);
  rows.push([n,neg,zero,pos,neg+zero+pos,second.reduce((a,b)=>a+b)]);
}
const data=require('node:fs').readFileSync(__dirname+'/b287271.txt','utf8')
  .split(/\r?\n/).filter(x=>/^\d/.test(x));
assert.equal(data.length,87);
data.forEach((line,i)=>assert.deepEqual(line.trim().split(/\s+/).map(Number),[i,rows[i][4]]));
assert.equal(rows.filter(([n,,,,a])=>a!==(n%4===1?3:4)).at(-1)[0],16);
console.log('n,negative,zero,positive,Descartes,Horner');
for(const row of rows)console.log(row.join(','));
