'use strict';
// OEIS A375007: t is a term iff the only k in [1, t] with
//   t mod k == floor((t-k)/k) mod k
// are k = 1 and k = t.
// Checks:
//  (1) brute-force definition for t <= T1 reproduces the OEIS data and gives
//      "t term  =>  t+1 prime or t in {3, 8, 24}"  and  "t > 3 term => 4 | t";
//  (2) the explicit witnesses of the proof, for every t <= T2:
//      t+1 = A*B, 2 <= A < B  ->  k = B-1;   t+1 = p^2, p >= 7  ->  k = p-2;
//      t+1 prime p == 3 (mod 4), p >= 5  ->  k = 2.
const assert = require('node:assert/strict');
const T1 = +(process.argv[2] || 20000), T2 = +(process.argv[3] || 1e7);
const ok = (t, k) => t % k === Math.floor((t - k) / k) % k;

const data = [1,2,3,4,8,24,28,40,60,112,316,508,568,760,796,1212,1228,2616,5296];
const spf = new Uint32Array(T2 + 2);
for (let i = 2; i <= T2 + 1; i++) if (!spf[i]) for (let j = i; j <= T2 + 1; j += i) if (!spf[j]) spf[j] = i;
const isPrime = n => n >= 2 && spf[n] === n;

// (1) brute force
const terms = [];
for (let t = 1; t <= T1; t++) {
  let term = true;
  for (let k = 2; k < t; k++) if (ok(t, k)) { term = false; break; }
  if (term) terms.push(t);
}
assert.deepEqual(terms.filter(t => t <= 5296), data, 'OEIS data');
for (const t of terms) {
  assert.ok(isPrime(t + 1) || [3, 8, 24].includes(t), 'theorem fails at t=' + t);
  if (t > 3) assert.equal(t % 4, 0, 'divisibility by 4 fails at t=' + t);
}
// (2) witnesses
let comp = 0, sq = 0, p3 = 0;
for (let t = 2; t <= T2; t++) {
  const m = t + 1, A = spf[m];
  if (A !== m) {                                   // m composite
    if (A * A !== m) { const B = m / A; const k = B - 1;    // smallest factor A < B
      assert.ok(k > 1 && k < t && ok(t, k), 'composite witness fails at t=' + t); comp++; }
    else if (A >= 7) { const k = A - 2; assert.ok(k > 1 && k < t && ok(t, k), 'square witness fails at t=' + t); sq++; }
  } else if (m % 4 === 3 && m >= 7) {              // m prime == 3 mod 4
    assert.ok(ok(t, 2), 'k=2 witness fails at t=' + t); p3++;
  }
}
console.log(`brute force t <= ${T1}: ${terms.length} terms, first ${data.length} match OEIS; theorem and 4 | t hold.`);
console.log(`witnesses t <= ${T2}: ${comp} composite (k = B-1), ${sq} prime squares (k = p-2), ${p3} primes 3 mod 4 (k = 2). All valid.`);
