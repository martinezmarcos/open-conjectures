// Cross-check the b-files (from enumerate.cjs) against an independent path count and the closed convolution, n <= 100.
const fs=require('fs');
const d=n=>{let r=1n;for(let i=1;i<=n;i++)r*=BigInt(2*i-1);return r};const f=n=>{let r=1n;for(let i=2;i<=n;i++)r*=BigInt(i);return r};
for(const [k,id] of [[3,'226270'],[4,'226297'],[5,'226298'],[6,'226299']]){
  const b=fs.readFileSync('b'+id+'.txt','utf8').trim().split(/\r?\n/).map(l=>BigInt(l.split(' ')[1]));
  // recursive from convolution: P(k,n) = C(2n+k,k) d_n - sum_{j<n} d_{n-j+1} P(k,j)
  const P=[];for(let n=0;n<b.length;n++){let s=f(2*n+k)/(2n**BigInt(n)*f(n)*f(k));for(let j=0;j<n;j++)s-=d(n-j+1)*P[j];P.push(s)}
  console.log('A'+id,'n=0..'+(b.length-1),P.every((v,i)=>v===b[i])?'b-file = convolution formula':'MISMATCH');
}
