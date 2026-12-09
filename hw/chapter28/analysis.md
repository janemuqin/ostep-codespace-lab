# COMP312 Operating Systems — Chapter 28 Homework (Locks — `x86.py`)
- **Student:** 순티엔 (SUN TIAN)
- **Student ID:** 23215198

---

## Q1–Q4: `flag.s` Broken Lock (`-t 2 -a bx=10,bx=10`, expected `count = 20`)
- Output:
  - Across `-i 1, 2, 3, 5, 10, 13, 20`, `flag.s` loses updates (`count = 10, 10, 13, 18, 19, 17, 19`); only `-i 11` reaches `20`.
- Analysis:
  - `flag.s` separates testing (`mov flag, %ax; test $0, %ax`) from setting (`mov $1, flag`). A context switch between those two instructions lets both threads enter the critical section simultaneously; `-i 11` succeeds only by coincidence because timer interrupts align with loop boundaries.

## Q5–Q8: `test-and-set.s` Atomic Hardware Lock
- Output:
  - Every fixed interval (`-i 1, 2, 3, 5, 10, 11, 13, 20`) and every random interrupt seed (`-r -s 0..2`) finishes with exact `count = 20`.
- Analysis:
  - `xchg %ax, mutex` atomically reads the old lock value and writes `1` in a single uninterruptible instruction, enforcing mutual exclusion regardless of interrupt timing.

## Q9–Q11: `ticket.s` Ticket Lock & Fairness
- Output:
  - Across `-i 1, 3, 5, 10`, `ticket.s` consistently reaches `count = 20` while alternating strictly between threads (`ticket == turn`).
- Analysis:
  - `fetchadd` assigns monotonically increasing tickets and releases them in FIFO order (`turn++`), guaranteeing both mutual exclusion and bounded-wait fairness without starvation.

## Q12–Q13: Spin vs. Yield Instruction Overhead (`test-and-set.s` vs. `yield.s`, ideal = `222`)
- Output:
  - `-i 3`: `tas = 306`, `yield = 336` (`-30` saved — yield costs more).
  - `-i 5`: `tas = 298`, `yield = 306` (`-8` saved — yield costs more).
  - `-i 9`: `tas = 294`, `yield = 276` (`+18` saved).
  - `-i 15`: `tas = 358`, `yield = 276` (`+82` saved).
- Analysis:
  - Calling `yield` is not free: at short interrupt intervals (`-i 3, 5`), context-switch overhead exceeds brief spinning; at longer time slices (`-i 9, 15`), yielding immediately avoids burning an entire slice in a spin loop.
