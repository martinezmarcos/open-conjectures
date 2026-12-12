// Weighted paths: up/down steps, first two ups, height>=2 after, close at height h weighs h; ends at k with n closes.
const P=(k,n)=>{let L=2*n+k;let dp=new Map([['2',1n]]);for(let s=2;s<L;s++){const nd=new Map();for(const[h0,v]of dp){const h=+h0;const add=(g,w)=>nd.set(String(g),(nd.get(String(g))||0n)+v*w);add(h+1,1n);if(h-1>=2)add(h-1,BigInt(h));}dp=nd}return dp.get(String(k))||0n};
const d=n=>{let r=1n;for(let i=1;i<=n;i++)r*=BigInt(2*i-1);return r};const f=n=>{let r=1n;for(let i=2;i<=n;i++)r*=BigInt(i);return r};
let ok=true;for(let k=2;k<=8;k++){const row=[];for(let n=0;n<=40;n++){row.push(P(k,n));let s=0n;for(let j=0;j<=n;j++)s+=d(n-j+1)*P(k,j);if(s!==f(2*n+k)/(2n**BigInt(n)*f(n)*f(k)))ok=false}console.log('k='+k,row.slice(0,7).join(' '))}
console.log('convolution identity k=2..8, n<=40:',ok);
