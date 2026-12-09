# COMP312 Operating Systems — Chapter 31 Homework (Semaphores — `threads-sema`)
- **Student:** 순티엔 (SUN TIAN)
- **Student ID:** 23215198

---

## Q1: `fork-join.c`
- Output:
  - `parent: begin` -> (1s sleep) -> `child` -> `parent: end`
- Analysis:
  - Initializing semaphore `s` to `0` forces `Sem_wait(&s)` in the parent thread to block until the child finishes its work and calls `Sem_post(&s)`, guaranteeing proper join ordering regardless of scheduling.

## Q2: `rendezvous.c`
- Output:
  - Both `child 1: before` and `child 2: before` execute before either `child 1: after` or `child 2: after`.
- Analysis:
  - Two semaphores `s1` and `s2` initialized to `0` synchronize the two threads. Each thread posts its own semaphore before waiting on the peer semaphore (`post` before `wait`), avoiding mutual deadlock.

## Q3: `barrier.c`
- Output:
  - All 4 `child X: before` lines complete before any `child X: after` line runs.
- Analysis:
  - A `mutex` semaphore (`1`) protects the arrival counter `count`, while a `turnstile` semaphore (`0`) blocks arriving threads. The `N`-th thread unlocks `turnstile`, and each awakened thread immediately posts `turnstile` to release the next waiting thread.

## Q4: `reader-writer.c` (Writer Starvation)
- Output:
  - With 3 readers, 1 writer, and 5 loops (`usleep(50000)` per read), all 15 `read 0` operations finish continuously while `write 1` through `write 5` are delayed until the very end.
- Analysis:
  - The first reader acquires `writelock` and only the last active reader releases it. When overlapping readers keep `readers > 0`, the writer remains indefinitely blocked.

## Q5: `reader-writer-nostarve.c`
- Output:
  - `write 1` through `write 5` interleave cleanly among `read` operations instead of starving until the end.
- Analysis:
  - Adding a `turnstile` semaphore (`1`) that writers hold while waiting for `writelock` prevents newly arriving readers from bypassing a waiting writer, allowing active readers to drain and the writer to proceed fairly.

## Q6: `mutex-nostarve.c`
- Output:
  - All 4 threads complete `1000` iterations each (`counter = 4000, expected = 4000`).
- Analysis:
  - Morris two-room turnstile algorithm (`t1 = 1`, `t2 = 0`, `room1`, `room2`) batches waiting threads into a bounded queue so no thread can be starved indefinitely by newly arriving contenders.
