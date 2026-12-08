# COMP312 Operating Systems — Chapter 19 Homework (TLB Measurement: `tlb.c`)
- **Student:** 순티엔 (SUN TIAN)
- **Student ID:** 23215198

---

## Q1–Q7: TLB Size & Access Latency Measurement (`1` to `8192` Pages)
- Output:

| Pages Touched | Avg Time per Access (ns) |
| :---: | :---: |
| 1 | 0.700 |
| 2 | 1.022 |
| 4 | 1.127 |
| 8 | 0.503 |
| 16 | 7.330 |
| 32 | 18.082 |
| 64 | 10.870 |
| 128 | 10.883 |
| 256 | 12.123 |
| 512 | 13.113 |
| 1024 | 11.874 |
| 2048 | 14.036 |
| 4096 | 12.509 |
| 8192 | 12.404 |

- Analysis:
  - **Timer & Compiler (`Q1`, `Q5`):** Used `clock_gettime(CLOCK_MONOTONIC)` across millions of iterations and read `a[0]` into a `volatile` sink so `-O2` cannot optimize away the loop.
  - **CPU Pinning & Initialization (`Q6`, `Q7`):** Pinned execution to CPU 0 via `sched_setaffinity` to prevent cross-core TLB flushes, and pre-touched all pages before timing to eliminate demand-zeroing page faults.
  - **TLB & Cache Hierarchy:** Latency stays flat at small page counts when accesses hit L1 cache and L1 DTLB, jumps once stride accesses exceed L1 cache set associativity (~16 pages), and rises again at large page counts (1024–4096+ pages) when exceeding the second-level TLB (STLB) capacity.
