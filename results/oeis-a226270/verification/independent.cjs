// Independent check (not Astra's code). Part 1: brute force from Ocneanu's recursive definition.
const isFamily = w => { // w: array of distinct numbers
  if (w.length < 2) return false;
  let i = 0; while (i + 1 < w.length && w[i+1] > w[i]) i++;          // increasing run to peak
  if (i === w.length - 1) return false;                              // need at least one blue
  for (let j = i + 1; j + 1 < w.length; j++) if (w[j+1] > w[j]) return false; // decreasing after peak
  return w[w.length-1] < w[0] && w[i+1] < w[0];                      // all blues below first red
};
const NMAX = 4, KMAX = 6;
const counts = {}; const seen = new Set(); let dup = 0;
function rec(word, active, buds) {
  const t = word.length, k = active.length;
  if (k <= KMAX) {
    const act = word.filter(x => active.includes(x));
    let p = 0; while (p + 1 < act.length && act[p+1] > act[p]) p++; p++;
    const key = `${k},${p},${buds}`; counts[key] = (counts[key]||0) + 1;
    const s = word.join(','); if (seen.has(s)) dup++; seen.add(s);
  }
  if (buds === NMAX && k <= 2) {} // can still grow
  for (const m of active) {
    const pos = word.indexOf(m), nw = word.slice(0,pos).concat([t+1], word.slice(pos));
    const act = nw.filter(x => x === t+1 || active.includes(x));
    if (isFamily(act)) { if (k + 1 <= KMAX + (NMAX - buds)) rec(nw, active.concat([t+1]), buds); }
    else if (buds < NMAX) rec(nw, active.filter(x => x !== m), buds + 1);
  }
}
rec([2,1],[1,2],0);
console.log('duplicate final words:', dup);
for (let k = 2; k <= KMAX; k++) { const rows = [];
  for (let p = 1; p < k; p++) { const r=[]; for (let n=0;n<=NMAX;n++) r.push(counts[`${k},${p},${n}`]||0); rows.push(`p=${p}: ${r.join(' ')}`); }
  console.log(`k=${k}`, rows.join(' | ')); }
// Part 2: algebra with BigInt power series mod x^N
const N = 25, Z = () => Array(N).fill(0n);
const mul = (a,b)=>{const c=Z();for(let i=0;i<N;i++)if(a[i])for(let j=0;i+j<N;j++)c[i+j]+=a[i]*b[j];return c};
const inv = a=>{if(a[0]!==1n)throw'unit';const b=Z();b[0]=1n;for(let n=1;n<N;n++){let s=0n;for(let i=1;i<=n;i++)s+=a[i]*b[n-i];b[n]=-s}return b};
const d = n => { let r=1n; for (let i=1;i<=n;i++) r*=BigInt(2*i-1); return r; };
const a = []; for (let n=0;n<N;n++){ let s=0n; for(let k=0;k<n;k++) s+=d(n+1-k)*a[k]; const top=BigInt(n+1)*d(n+2); if(top%3n)throw'nonint'; a.push(n===0?1n:top/3n - s); }
console.log('recurrence terms:', a.slice(0,11).join(','));
const F = Z(); F[0]=1n; for (let n=1;n<N;n++) F[n]=2n*a[n-1];
// S-fraction weights 2,5,4,7,6,9,8,...
const sw = i => BigInt(i===0?2:(i%2===1? i+4 : i+2));
let T = Z(); T[0]=1n; for (let i=2*N+5;i>=0;i--){ const u=Z(); u[0]=1n; const xt=Z(); for(let j=0;j+1<N;j++) xt[j+1]=-sw(i)*T[j]; T=inv(u.map((v,j)=>v+xt[j])); }
console.log('S-fraction matches:', T.every((v,i)=>v===F[i]));
// J-fraction 1/(1+3x-5x/(1+5x-7x/(...)))
let J = Z(); J[0]=1n; for (let i=2*N+5;i>=0;i--){ const c=BigInt(3+2*i), e=BigInt(5+2*i); const den=Z(); den[0]=1n; den[1]=c; for(let j=0;j+1<N;j++) den[j+1]-=e*J[j]; J=inv(den); }
console.log('J-fraction matches:', J.every((v,i)=>v===F[i]));
// A000698 identity
const A=a.slice(); const den=Z(); den[0]=1n; den[1]=-2n; for(let j=0;j+2<N;j++) den[j+2]-=6n*A[j];
const G = inv(den).map(v=>v); const C = Z(); C[0]=1n; for(let j=0;j+1<N;j++) C[j+1]+=G[j];
const c698=[1n]; for(let n=1;n<N;n++){let s=d(n);for(let k=1;k<n;k++)s-=d(k)*c698[n-k];c698.push(s)}
console.log('A000698 identity matches:', C.every((v,i)=>v===c698[i]), C.slice(0,8).join(','));
