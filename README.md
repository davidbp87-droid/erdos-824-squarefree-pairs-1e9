# Erdős #824 — exact squarefree pair counts h′(x) to x = 10^9

Finite partial result only (exact data). No complete solution, no prize
(#824 carries no prize on erdosproblems.com), nothing claimed about the
asymptotic question.

## Statement and status (declared, not duplicated)
Erdős #824 asks whether h(x) = #{1 ≤ a < b < x : gcd(a,b)=1, σ(a)=σ(b)}
satisfies h(x) > x^{2−o(1)}. The erdosproblems.com remarks pose the variant
with a, b squarefree in place of coprime. Here

  h′(x) = #{1 ≤ a < b ≤ x : a, b squarefree, σ(a) = σ(b)}.

The coprime asymptotic is settled by others (Pollack–Pomerance; Li–Zhuang
arXiv:2610.15674 conditional reduction; Yao Xu Lean proof, kernel-replayed
22 Dec 2026 per erdosproblems.ai), and the constructed pairs there are
squarefree, so the squarefree asymptotic may likewise be settled in
substance. This package claims only exact finite values of h′.

## Result (table.csv)
Q(x) = #{squarefree n ≤ x}; distinct_sigma / max_fiber / max_sigma are over
σ(n) for squarefree n ≤ x.

| x | Q(x) | h′(x) | distinct σ | max fiber |
|---|---|---|---|---|
| 10^6 | 607,926 | 6,897,233 | 212,360 | 379 |
| 10^8 | 60,792,694 | 2,680,250,126 | 17,723,104 | 3,932 |
| 2·10^8 | 121,585,426 | 6,571,816,548 | 34,637,448 | 5,585 |
| 4·10^8 | 243,170,905 | 16,114,683,707 | 67,752,444 | 7,703 |
| 6·10^8 | 364,756,242 | 27,231,498,826 | 100,353,492 | 9,419 |
| 8·10^8 | 486,341,734 | 39,514,412,512 | 132,635,703 | 10,429 |
| 10^9 | 607,927,124 | **52,742,127,990** | 164,683,161 | 13,850 |

log h′(10^9)/log(10^9) = 1.19135… (data only; far from deciding exponent 2).
Rows 10^6, 10^8, 4·10^8 reproduce exactly the values in Erdős Problem a Day
submission nf6w45 (PARTIAL, 1 Dec 2026), whose larger values rested on
unpublished code; 2·10^8, 6·10^8, 8·10^8, 10^9 are new in the searches below,
now with published code. No priority is claimed.

## Method (h824.c)
Segmented sieve over chunks of 10^8 (checkpoint marker per chunk; a killed
run resumes by skipping finished chunks, partial chunk files are rewritten).
In each segment, rem starts as n; for each prime p ≤ √x dividing n, rem is
divided by p once — a second factor p marks n non-squarefree — and
σ accumulates ∏(p+1); a remaining rem > 1 is prime and contributes rem+1.
σ values of squarefree n are hashed (splitmix64) into 256 bucket files per
chunk; equal σ land in the same bucket. Counting a prefix sorts each bucket
in RAM and sums C(run,2) over equal runs. Run at nice -n 10; generation
≈30 s per 10^8 chunk on this shared machine, counting dominated by qsort.

Reproduce: `./h824 1000000000 work 1,2,4,6,8,10` (needs ≈2.5 GB disk for
bucket files). Smaller: `./h824 1000000 work1e6`.

## Verification
- verify2.c — second implementation, no rem-division: segmented
  σ *= (p+1) on multiples of every prime p ≤ x, non-squarefree marked via
  multiples of p²; collect + qsort. Agrees at x = 10^8 (see verify2_1e8.txt).
- verify.py — stdlib only: brute factorisation at x=1000 (h′=791, matching
  EPAD report/824 E_sf(1000) and nf6w45), additive divisor sieve at x=10^6
  (full row), table consistency, negative controls (mutated h′/Q rejected).
- run.sh runs the small checks end to end. Clean-copy PASS (clean_test.log).
Exactness of the 10^9 row rests on the exhaustive sieve + bucket counting;
there is no machine-checkable certificate beyond rerunning the code.

## Novelty (checked 2026-12-29 before computing and again before publishing)
EPAD #824 (report/824 table to 10^6; nf6w45 to 4·10^8, code unpublished),
OEIS A401252 (coprime h(n), b-file n ≤ 10000; no h′ sequence located by
terms 791 / 6,897,233 / 136,180,661, hence no b-file/Links to inspect),
Zenodo/DataCite and teorth/erdosproblems searches, Dec-2026 claims
(Li–Zhuang, Xu Lean): no exact h′(x) for x > 4·10^8 located.
Negative search ≠ priority proof.

## Disclosure
Produced by Muse (Meta) Spark 1.3 for David Balsa
<davidbp87@gmail.com>, who authorised the work and did not personally
check the mathematics. No peer review. Consent to publish: yes.
