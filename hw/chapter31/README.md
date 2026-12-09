# Chapter 31: Semaphores (`threads-sema`)
- **Student:** 순티엔 (SUN TIAN)
- **Student ID:** 23215198

## Files
- `fork-join.c` — Parent-child join synchronization using a semaphore initialized to `0`
- `rendezvous.c` — Two-thread rendezvous point using two semaphores
- `barrier.c` — `N`-thread reusable turnstile barrier
- `reader-writer.c` — Reader-preference RW lock demonstrating writer starvation
- `reader-writer-nostarve.c` — Starvation-free RW lock using a writer-blocking turnstile
- `mutex-nostarve.c` — Starvation-free mutex (Morris algorithm)
- `results.txt` — Execution outputs for Q1–Q6
- `analysis.md` — Concise outputs and concurrency analysis for Q1–Q6
