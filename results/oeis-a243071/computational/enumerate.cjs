'use strict';
// Exact enumeration by nondecreasing prime indices. Run with node --single-threaded.
const primes=[0];
for(let i=2;primes.length<=256;i++){
  let j=1;while(j<primes.length && i%primes[j])j++;
  if(j===primes.length)primes.push(i);
}
const T=Array.from({length:32},(_,i)=>2**i|0);
const bit=i=>i>=32?0:T[i];
const e=new Uint16Array(257);
let nodes=0, collisions=0,hits=[],K,cap,sq;
function verify(x,word,depth){
  collisions++;
  let n=1n,a=1n+(1n<<BigInt(e[K]));
  for(let i=K;i>=2;i--){
    n*=BigInt(primes[i])**BigInt(e[i]);
    if(i<K)a=1n+(a<<BigInt(1+e[i]));
  }
  if(Number(BigInt.asIntN(32,n))!==x||Number(BigInt.asIntN(32,a))!==word)throw Error('residue');
  if(n<(1n<<BigInt(K-2+depth))||n>=(1n<<BigInt(K-1+depth)))return;
  if(n.toString(2).split('1').length-1!==K)return;
  if(n===a)hits.push(n.toString());
}
// Budget = ceil(2^(K-1) / product(p/2)). ceil alone cannot be
// iterated without slack. Rounding upward only enlarges the search.
// Keep a factor 256 when possible. Stop branches at budget <= scale.
let scale;
function visit(start,depth,budget,x,word){
  nodes++;
  if(x===word)verify(x,word,depth);
  if(depth===cap)return;
  for(let i=start;i<=K-(sq?1:0);i++){
    const b=Math.ceil(2*budget/primes[i]);
    if(b<=scale)break;
    e[i]++;
    // Inserting a zero before bit i-1 shifts the whole upper block.
    // All earlier insertions are at or below this position.
    const pos=i-1+depth-1;
    const hi=pos>=32?0:(word & (-bit(pos)));
    visit(i+sq,depth+1,b,Math.imul(x,primes[i]),(word+hi)|0);
    e[i]--;
  }
}
function run(lo,hi,square){
  sq=square;cap=Infinity;
  for(K=lo;K<=hi;K++){
    nodes=collisions=0;hits=[];e[K]=1;
    scale=2**Math.min(8,52-K);
    visit(2,1,Math.ceil(2**K*scale/primes[K]),primes[K],(bit(K)-1)|0);
    console.log(K,sq,nodes,collisions,JSON.stringify(hits));
    e[K]=0;
  }
}
if(!process.argv.includes("--resume50"))run(2,44,0);
run(process.argv.includes("--resume50")?50:45,51,1);

