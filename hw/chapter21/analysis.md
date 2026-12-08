# COMP312 Operating Systems — Chapter 21 Homework (Beyond Physical Memory: `vmstat` and `mem.c`)
- **Student:** 순티엔 (SUN TIAN)
- **Student ID:** 23215198

---

## Q1: Run `vmstat 1`, then `./mem 1`. How does CPU usage change?
- Output:
  - Before running `./mem 1`, idle (`id`) stays near 95–100% while user (`us`) and system (`sy`) CPU usage remain near 0%.
  - Once `./mem 1` starts, user CPU (`us`) jumps to saturate one core (e.g., ~25–50% on a multi-core VM) while `sy` stays low.
- Analysis:
  - A 1 MB array fits entirely inside CPU caches and RAM, so the process spins continuously in user space (`p[i] += 1`) without blocking on kernel page faults or disk I/O.

## Q2: Watch `swpd` and `free` during `./mem 1024`, and after `Ctrl-C`.
- Output:
  - During `./mem 1024`, `free` drops by ~1,048,576 KB (1 GB) as pages are faulted in; `swpd` stays `0` because the container has ample physical RAM.
  - After terminating `./mem 1024`, `free` immediately rebounds by ~1 GB.
- Analysis:
  - `malloc()` reserves virtual address space lazily; physical frames are only deducted from `free` on first write (`loop 0`) and are reclaimed by the kernel upon process exit.

## Q3–Q4: Exceed memory (`si`/`so`), CPU utilization, and block I/O (`bi`/`bo`).
- Output:
  - Within physical RAM limits (`<= 2048 MB`), `si` and `so` remain `0`, block I/O (`bi`/`bo`) stays near zero, and `wa` (I/O wait) is `0`.
  - When allocation exceeds physical memory and swap is active, `so` (swap-out) and `si` (swap-in) spike every loop, `bo`/`bi` rise sharply, and CPU shifts from `us` into `sy` and `wa` (thrashing).
- Analysis:
  - Once the working set exceeds physical RAM, each sequential scan evicts pages needed moments later, turning memory accesses into synchronous block-device reads/writes.

## Q5: Fits vs. swapping: compare bandwidth.
- Output:
  - **Cold pass (`loop 0`, demand-zeroing):** `64–2048 MB` runs at `~887–1008 MB/s` (`2048 MB` took `2309.04 ms` at `886.95 MB/s`).
  - **Warm passes (`loop 1+`, fits in RAM):** Bandwidth jumps ~15x to `~12,600–16,500 MB/s` (`2048 MB` took `124.69 ms` at `16,424.47 MB/s`).
  - **Swapping regime:** Bandwidth collapses to disk/SSD swap throughput (typically tens to a few hundred MB/s).
- Analysis:
  - `loop 0` pays minor page-fault and zero-fill overhead per 4 KB page; subsequent in-RAM loops run at full DRAM bandwidth, whereas swapping bottlenecks on storage I/O.

## Q6–Q7: `swapon -s` & swap devices.
- Output:
  - Container environment check (`swapon -s` / `free -m`) recorded in `swap_info.txt`.
- Analysis:
  - If total allocation exceeds `RAM + Swap` (or exceeds `RAM` when swap is disabled in cloud containers), the Linux OOM killer immediately terminates the process (`Killed`). Faster swap devices (NVMe SSD vs. HDD or `zram`) raise thrashing bandwidth but remain orders of magnitude slower than DRAM.
