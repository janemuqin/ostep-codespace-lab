# COMP312 Operating Systems — Chapter 30 Homework (Condition Variables — `threads-cv`)
- **Student:** 순티엔 (SUN TIAN)
- **Student ID:** 23215198

---

## Q4–Q7: Where You Sleep Matters (`c3` holding lock vs. `c6` after unlock)
- Output:
  - Sleep at `c3` (holding mutex): `-m 1` takes `~13.01s`; `-m 3` takes `~12.01s` (10 items + 3 end-of-stream markers serialized).
  - Sleep at `c6` (after unlocking mutex): `-m 1` takes `~5.00s`; `-m 3` takes `~5.01s`.
- Analysis:
  - Sleeping at `c3` holds the shared mutex during the 1s simulated work, forcing all 3 consumers to run sequentially. Moving sleep to `c6` releases the mutex before sleeping, allowing all 3 consumers to overlap their work in parallel.

## Q9: `main-one-cv-while` (1 Producer + 2 Consumers)
- Output:
  - Hangs/deadlocks in `3 / 3` runs (`exit_code=124`).
- Analysis:
  - With a single condition variable shared by producers and consumers, a waking consumer can signal another sleeping consumer instead of the producer. Once the buffer is empty, all threads end up asleep waiting for a signal that never arrives.

## Q10: `main-two-cvs-if` (1 Producer + 2 Consumers)
- Output:
  - Fails with `error: tried to get an empty buffer`.
- Analysis:
  - Mesa semantics do not guarantee the condition still holds when a thread wakes up. With 2 consumers, a second consumer can slip in and empty the buffer before the signaled consumer resumes; using `if` instead of `while` skips re-checking `num_full == 0`.

## Q11: `main-two-cvs-while-extra-unlock` vs. `main-two-cvs-while`
- Output:
  - Code diff reveals extra `Mutex_unlock(&m)` / `Mutex_lock(&m)` calls wrapping `do_fill()` and `do_get()` inside the critical section, leaving shared buffer updates unprotected.
- Analysis:
  - Unlocking the mutex prematurely before `do_fill()` and `do_get()` breaks mutual exclusion on buffer state (`fill_ptr`, `use_ptr`, `num_full`), creating a race condition where concurrent producers or consumers can overwrite or read invalid buffer slots.
