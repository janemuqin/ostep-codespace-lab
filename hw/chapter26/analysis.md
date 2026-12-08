# COMP312 Operating Systems — Chapter 26 Homework (Concurrency: An Introduction — `x86.py`)
- **Student:** 순티엔 (SUN TIAN)
- **Student ID:** 23215198

---

## Q1–Q3: `loop.s` trace & interrupt behavior
- Output:
  - Single-threaded `loop.s` decrements `%dx` down to `0` (`sub $1, %dx; test $0, %dx; jgt .top; halt`).
- Analysis:
  - Without shared memory writes, register state is saved and restored cleanly across context switches.

## Q4–Q5: `looping-race-nolock.s` (`-t 1` vs `-t 2 -a bx=3`)
- Output:
  - Single-threaded `-a bx=3` ends with `x = 3` at address `2000`; two threads (`-t 2 -a bx=3`) yield `x = 3` at `-i 1, 2` (lost updates) and `x = 6` at `-i 3`.
- Analysis:
  - Each thread runs 3 loop iterations (`%bx = 3 -> 2 -> 1 -> 0`). With `-i 1` or `-i 2`, a timer interrupt splits the read-modify-write sequence, causing both threads to read the same stale value and overwrite each other.

## Q6: Random interrupts (`-i 4 -r`, seeds `0..5`): Where is the critical section?
- Output:
  - Final values at address `2000` vary across seeds (`5, 3, 6, 3, 4...` instead of expected `6`).
- Analysis:
  - The exact critical section is the 3-instruction sequence `mov 2000, %ax` -> `add $1, %ax` -> `mov %ax, 2000`. Any context switch between the load (`mov 2000, %ax`) and store (`mov %ax, 2000`) causes a lost update.

## Q7–Q8: Fixed interrupt intervals (`-i 1..12` for `bx=1` and `bx=100`)
- Output:
  - For both `bx=1` (expected `2`) and `bx=100` (expected `200`), `-i 3, 6, 9, 12` produce the exact expected totals (`2` and `200`), whereas `-i 1, 2, 4, 5, 7, 8` produce lower values (`1, 100, 150, 160, 157`).
- Analysis:
  - Each loop iteration consists of `6` instructions (`3` inside the critical section + `3` loop control). Multiples of `3` (`3, 6, 9, 12`) align context switches strictly at the boundary of the 3-instruction critical section, preventing interleaved updates.

## Q9–Q10: `wait-for-me.s` (`-a ax=1,bx=0` vs `-a ax=0,bx=1`)
- Output:
  - Thread 0 (signaler) writes `1` to `2000` and halts; Thread 1 (waiter) repeatedly executes `mov 2000, %ax; test $1, %ax; jne .top` until seeing `1`.
- Analysis:
  - When Thread 1 runs first (`-a ax=0,bx=1`), it wastes entire time slices busy-waiting (spinning) until interrupted, showing that spin-waiting without OS sleep/yield primitives wastes CPU cycles on a uniprocessor.
