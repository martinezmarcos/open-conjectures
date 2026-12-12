"use strict";
const assert = require("node:assert/strict");
const known = {
  2:[1,3,21,207,2529,36243],
  3:[1,7,69,843,12081,197127],
  4:[1,12,159,2388,40221,751032],
  5:[1,18,309,5628,110781,2361222],
  6:[1,25,540,11760,268365,6495345]
};
// Return the red count or zero if the active subword fails the family test.
function family(a,h) {
  let r=1;
  while(r<h && a[r-1]<a[r]) ++r;
  if(r===h || a[r]>a[0]) return 0;
  for(let i=r+1;i<h;i++) if(a[i]>a[i-1]) return 0;
  return r;
}
const active=Array.from({length:17},()=>new Uint8Array(17));
active[2].set([2,1]);
const count=Array.from({length:7},()=>Array.from({length:6},()=>Array(7).fill(0)));
const friends=new Uint8Array(17);
function visit(t,h,b,r) {
  if(h<=6) {
    count[h][b][r]++;
    if(h===3 && b===1 && r===1) {
      const word=[2,1];
      for(let i=3;i<=t;i++) word.splice(word.indexOf(friends[i]),0,i);
      console.log("one bud, one red",word.join(""));
    }
  }
  if(t===16) return;
  const a=active[t], z=active[t+1];
  for(let i=0;i<h;i++) {
    friends[t+1]=a[i];
    for(let j=0;j<i;j++) z[j]=a[j];
    z[i]=t+1;
    for(let j=i;j<h;j++) z[j+1]=a[j];
    const reds=family(z,h+1);
    if(reds) {
      if(h+1<=6+5-b) visit(t+1,h+1,b,reds);
    } else if(b<5) {
      for(let j=i+1;j<h;j++) z[j-1]=a[j];
      const left=family(z,h-1);
      assert(left);
      visit(t+1,h-1,b+1,left);
    }
  }
}
visit(2,2,0,1);
for(let k=2;k<=6;k++) for(let r=1;r<k;r++){
  const row=count[k].map(v=>v[r]);
  console.log("brute k="+k+" reds="+r+" n=0..5", row.join(" "));
  assert.deepEqual(row,known[k]);
}
console.log("All table checks passed.");

// Continue independently, aggregating actual insertion choices by (reds,blues).
const N=100, limit=2*N+6;
const rows=Array.from({length:7},()=>[]);
let layer=new Map([[1001,1n]]);
for(let t=2;t<=limit;t++){
  const next=new Map();
  function add(r,s,v){
    if(r+s>6+N-(t+1-r-s)/2 || t+1-r-s>2*N) return;
    const key=r*1000+s;
    next.set(key,(next.get(key)||0n)+v);
  }
  for(const [key,v] of layer){
    const r=Math.floor(key/1000),s=key%1000,h=r+s,b=(t-h)/2;
    if(h<=6){
      if(r===1) rows[h][b]=v;
      if(b<=5) assert.equal(v,BigInt(count[h][b][r]));
    }
    add(r+1,s,v);
    if(r===1) add(1,s+1,v);
    else add(r-1,s,BigInt(r)*v);
    if(s>1) add(r,s-1,BigInt(s-1)*v);
  }
  layer=next;
}
const d=[1n];
for(let n=1;n<=N+2;n++) d.push(d[n-1]*BigInt(2*n-1));
for(let k=2;k<=6;k++){
  let m=1n;
  for(let n=0;n<=N;n++){
    if(n) m=m*BigInt((2*n+k)*(2*n+k-1))/BigInt(2*n);
    let conv=0n;
    for(let i=0;i<=n;i++) conv+=rows[k][i]*d[n-i+1];
    assert.equal(conv,m);
    if(k===3) assert.equal(3n*conv,BigInt(n+1)*d[n+2]);
  }
  console.log("DP k="+k+" n=0..10",rows[k].slice(0,11).join(" "));
}
assert.deepEqual(rows[3].slice(6,11),[3595509n,72393003n,1594224801n,38123341767n,984142175589n]);
console.log("General convolution k=2..6 and Bala recurrence k=3 passed n=0..100. Predictions passed n=6..10.");
require("node:fs").writeFileSync("rows.csv","n,k2,k3,k4,k5,k6\n"+
  rows[3].map((_,i)=>[i,...rows.slice(2).map(row=>row[i])].join(",")).join("\n")+"\n");
