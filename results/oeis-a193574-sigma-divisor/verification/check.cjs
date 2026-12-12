'use strict';
// Verification for OEIS A193574: a(n) = smallest divisor of sigma(n) not dividing n.
// Checks, for 2 <= n <= N:
//   (1) the first OEIS terms;
//   (2) a(n) > n  implies  a(n) = sigma(n)                  (the conjecture);
//   (3) a(n) > n  iff  sigma(n) is prime                    (Corollary, (1) <=> (2));
//   (4) sigma(n) prime  implies  n = 2 or n = p^(2k), 2k+1 prime    (Corollary, (2) => (3));
// and the inequality f(j+1) <= 2^j for 2 <= j <= 60 used in the second proof (PROOF.md Lemma 4),
// where f(k) = prod_{i<=k} p_i/(p_i - 1) over the first k primes.
// Usage: node check.cjs [N]   (default N = 10^7)
const assert = require('node:assert/strict');
const N = +(process.argv[2] || 1e7);

const sig = new Float64Array(N + 1);            // sigma(n) < 2^53 for n <= 10^7
for (let d = 1; d <= N; d++) for (let k = d; k <= N; k += d) sig[k] += d;

function isPrime(x) {                           // deterministic trial division, x < 2^53
  if (x < 2) return false;
  if (x % 2 === 0) return x === 2;
  for (let d = 3; d * d <= x; d += 2) if (x % d === 0) return false;
  return true;
}
function a(n) {
  const s = sig[n], big = [];
  for (let d = 1; d * d <= s; d++) {
    if (s % d) continue;
    if (n % d) return d;                        // smallest small divisor not dividing n
    big.push(s / d);
  }
  big.sort((x, y) => x - y);                    // large cofactors in increasing order
  for (const x of big) if (n % x) return x;
  throw new Error('no divisor found for n=' + n);
}
// smallest prime factor sieve for the prime-power test in (4)
const spf = new Uint32Array(N + 1);
for (let i = 2; i <= N; i++) if (!spf[i]) for (let k = i; k <= N; k += i) if (!spf[k]) spf[k] = i;
function primePowerExp(n) { const p = spf[n]; let e = 0; while (n % p === 0) { n /= p; e++; } return n === 1 ? e : 0; }

// (1) OEIS data, offset 2
const data = [3,2,7,2,4,2,3,13,3,2,7,2,3,2,31,2,13,2,3,2,3,2,5,31,3,2,8,2,4,2,3,2];
data.forEach((v, i) => assert.equal(a(i + 2), v, 'OEIS term n=' + (i + 2)));

let big = 0;
const list = [];
for (let n = 2; n <= N; n++) {
  const v = a(n), s = sig[n], sp = isPrime(s);
  if (v > n) { big++; assert.equal(v, s, 'conjecture fails at n=' + n); list.push(n); }
  assert.equal(v > n, sp, 'Corollary (1)<=>(2) fails at n=' + n);
  if (sp) {
    const e = primePowerExp(n);
    assert.ok(n === 2 || (e > 0 && e % 2 === 0 && isPrime(e + 1)), 'Corollary (2)=>(3) fails at n=' + n);
  }
}
// PROOF.md Lemma 4: f(j+1) <= 2^j for j >= 2 (exact rational comparison)
const primes = []; for (let p = 2; primes.length < 61; p++) if (isPrime(p)) primes.push(p);
let num = 1n, den = 1n;
for (let k = 1; k <= 61; k++) {
  num *= BigInt(primes[k - 1]); den *= BigInt(primes[k - 1] - 1);
  const j = k - 1;                              // now num/den = f(j+1)
  if (j >= 2) assert.ok(num <= (1n << BigInt(j)) * den, 'Lemma 4 fails at j=' + j);
}
console.log(`N = ${N}: ${big} values n with a(n) > n, all with a(n) = sigma(n) prime.`);
console.log('First of them:', list.slice(0, 20).join(', '));
console.log('All checks passed (OEIS terms, conjecture, Corollary (1)<=>(2) and (2)=>(3), Lemma 4 for j <= 60).');
