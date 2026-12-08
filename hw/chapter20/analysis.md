# COMP312 Operating Systems — Chapter 20 Homework (Multi-level Page Tables: `paging-multilevel-translate.py`)
- **Student:** 순티엔 (SUN TIAN)
- **Student ID:** 23215198

---

## Q1: Registers to locate a two-level table? A three-level one?
- Output:
  - Both a two-level and a three-level page table require only **1** hardware register (the Page Directory Base Register, `PDBR`).
- Analysis:
  - The hardware only needs the physical base address of the top-level page directory (`PDBR`). Each valid entry at level $k$ stores the Physical Frame Number (`PFN`) pointing directly to the base of the next-level page table, chaining down to the final physical data page.

## Q2: Translate seeds `0`, `1`, `2` (`-c`). Memory references per lookup?
- Output:
  - Across 30 virtual addresses (`seeds 0, 1, 2`, 10 VAs each):
    - **Valid translations:** `14` lookups — **3** memory references each (`1` PDE read + `1` PTE read + `1` target data read).
    - **PTE invalid faults:** `13` lookups — **2** memory references each (`1` PDE read + `1` invalid PTE read).
    - **PDE invalid faults:** `3` lookups — **1** memory reference each (`1` invalid PDE read, short-circuiting early).
- Analysis:
  - On a TLB miss, a two-level page table requires walking both page-table levels before accessing the actual byte in memory (3 total memory references on a valid translation, or fewer if an upper-level entry is invalid).

## Q3: How will page-table references behave in the cache?
- Output:
  - Page directory entries (PDEs) and active page table entries (PTEs) exhibit strong **spatial and temporal locality** in hardware CPU caches (L1/L2/L3).
- Analysis:
  - Multiple consecutive virtual pages share the exact same PDE and reside in the same 32-byte PTE page frame. Once the first lookup fetches a PDE or PTE line into the CPU data cache, subsequent TLB misses to nearby virtual addresses hit the fast on-chip cache rather than going to slow main DRAM.
