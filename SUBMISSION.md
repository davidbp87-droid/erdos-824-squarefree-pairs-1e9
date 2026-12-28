# Submission — Erdős #824, finite partial (exact squarefree pair counts)

Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes.
Produced with Muse (Meta) Spark 1.3; David authorised the work and did
not personally check the mathematics. No peer review.

Finite partial only: no complete solution, no prize, asymptotic untouched.
The coprime version of #824 is settled by others (Pollack–Pomerance;
Li–Zhuang; Yao Xu Lean proof kernel-replayed Dec 2026), and their pairs are
squarefree, so the squarefree asymptotic may be settled in substance too.
This submission is exact finite data for the squarefree variant
h′(x) = #{a < b ≤ x : a, b squarefree, σ(a) = σ(b)}:

h′(10^8) = 2,680,250,126; h′(2·10^8) = 6,571,816,548;
h′(4·10^8) = 16,114,683,707; h′(6·10^8) = 27,231,498,826;
h′(8·10^8) = 39,514,412,512; h′(10^9) = 52,742,127,990,
with Q(10^9) = 607,927,124 squarefree integers, 164,683,161 distinct σ
values and largest fiber 13,850. Rows 10^6/10^8/4·10^8 reproduce EPAD
nf6w45 (whose larger values rested on unpublished code); the rest are new
in searches of 2026-12-29 (EPAD, OEIS A401252 terms/b-file/Links,
Zenodo/DataCite, teorth, Dec-2026 claims; negative ≠ priority).

Method: segmented multiplicative sieve (h824.c, checkpointed 10^8 chunks,
hash-bucket counting). Verification: verify2.c second implementation agrees
at 10^8; verify.py brute force (x=1000, h′=791) + additive sieve (x=10^6) +
negative controls; clean-copy run.sh PASS; SHA256SUMS included.
