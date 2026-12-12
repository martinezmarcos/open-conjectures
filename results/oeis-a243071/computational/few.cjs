'use strict';
// At most eight factors counted with multiplicity, beyond the general table.
const p=[0];
for(let x=2;p.length<=127;x++)if(p.slice(1).every(q=>x%q))p.push(x);
const bit=j=>j<32?1<<j:0;
for(let K=45;K<=127;K++){
  let max=p[K],vis=0,calls=0,hits=[];
  if(BigInt(max)**8n < 1n<<BigInt(K+6)){
    console.log(K,'size');continue;
  }
  // For d factors already chosen, even the largest completion must
  // attain 2^(K+6). cpp[d] is the least required partial product.
  let cpp=[];
  for(let d=1;d<=8;d++)cpp[d]=((1n<<BigInt(K+6))-1n)/BigInt(max)**BigInt(8-d)+1n;
  const path=[K];
  function search(d,start,x,a){
    calls++;
    if(x===a){
      vis++;
      let n=1n,v=(1n<<BigInt(K))-1n;
      for(let j=0;j<d;j++){
        n*=BigInt(p[path[j]]);
        if(j){let shift=BigInt(path[j]+j-2);v+=(v>>shift)<<shift}
      }
      if(n===v)hits.push(n.toString());
    }
    if(d===8)return;
    for(let i=start;i<=K;i++){
      const b=i+d-2;
      path[d]=i;
      search(d+1,i,Math.imul(x,p[i]),(a+(a&-bit(b)))|0);
    }
  }
  // Only prune at the first three levels. Exact integer partial products.
  function front(d,start,x,a){
    if(BigInt(x)<cpp[d])return;
    if(d===4){search(d,start,x|0,a);return}
    if(x>=2**(K+d-2))throw Error('short prefix needs testing');
    for(let i=start;i<=K;i++){
      path[d]=i;
      front(d+1,i,x*p[i],(a+(a&-bit(i+d-2)))|0);
    }
  }
  front(1,2,max,-1);
  console.log(K,calls,vis,JSON.stringify(hits));
}
