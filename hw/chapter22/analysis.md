# COMP312 Operating Systems — Chapter 22 Homework (Page Replacement Policies: `paging-policy.py`)
- **Student:** 순티엔 (SUN TIAN)
- **Student ID:** 23215198

---

## Q1: Seeds `0`, `1`, `2` (`-n 10`): Compare `FIFO`, `LRU`, `OPT`
- Output:
  - **Seed 0 (`C=3`, 10 refs):** `FIFO` = `1` hit (`10.0%`), `LRU` = `2` hits (`20.0%`), `OPT` = `4` hits (`40.0%`).
  - **Seed 1 (`C=3`, 10 refs):** `FIFO` = `2` hits (`20.0%`), `LRU` = `2` hits (`20.0%`), `OPT` = `3` hits (`30.0%`).
  - **Seed 2 (`C=3`, 10 refs):** `FIFO` = `4` hits (`40.0%`), `LRU` = `4` hits (`40.0%`), `OPT` = `4` hits (`40.0%`).
- Analysis:
  - `OPT` achieves the theoretical upper bound by evicting the page referenced farthest in the future, whereas `LRU` and `FIFO` approximate it using past history.

## Q2: Cache size `5` worst-case streams (`FIFO`, `LRU`, `MRU`)
- Output:
  - **FIFO / LRU worst stream (`0..5` repeated 4x, 24 refs):** `C=5` yields `0` hits (`0.0%`); increasing cache by **+1 frame** (`C=6`) jumps to `18` hits (`75.0%`), matching `OPT` (`15` hits at `C=5`).
  - **MRU worst stream (`0..5` then `4,5,4,5...`):** `C=5` yields `0` hits (`0.0%`); `C=6` jumps to `18` hits (`75.0%`), matching `OPT` (`18` hits).
- Analysis:
  - Cyclic working sets that exceed cache capacity by just 1 page cause 100% miss thrashing; adding a single frame (`C=6`) eliminates capacity misses after cold loads.

## Q3–Q4: Random trace vs. Locality trace (`1,000` refs, `20` pages, `C=5`)
- Output:
  - **Random trace:** `FIFO`, `LRU`, `CLOCK`, and `RAND` all converge around `~25%` (`C / N = 5 / 20`), while `OPT` reaches `~51%`.
  - **Locality trace (80/20 hot set):** `LRU` (~`70%`) outperforms `RAND` (~`62%`) by ~8 percentage points; `CLOCK` (~`69%`) closely tracks `LRU`.
- Analysis:
  - Under uniform random access, history provides no predictive signal so realistic policies perform identically (~`C/N`). With temporal locality, `LRU` and `CLOCK` retain the hot working set, and `CLOCK` approaches `LRU` at minimal hardware bit cost.

## Q5: Real application trace (`valgrind` / page trace under `LRU`)
- Output:
  - Across `C = 2, 4, 16, 32` frames (`q5_results.txt`), hit rate climbs rapidly from ~`87%` (`C=2`) and ~`95%` (`C=4`) to `>98–99%` by `C=16–32` pages.
- Analysis:
  - Real programs touch hundreds of distinct pages over execution (`~254` pages for `ls`), yet their active working set at any moment fits comfortably within a small cache (`16–32` frames).
