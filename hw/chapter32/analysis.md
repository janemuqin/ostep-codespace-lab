# COMP312 Operating Systems — Chapter 32 Homework (Common Concurrency Problems — threads-bugs)
- **Student:** 순티엔 (SUN TIAN)
- **Student ID:** 23215198

---

## Q1-Q3: Deadlock Reproduction & Timing Sensitivity (vector-deadlock)
- Output:

    === Q1-Q3: vector-deadlock (-n 2 -d, deadlocked runs out of 20) ===
    -l 1 : 0 / 20
    -l 10 : 0 / 20
    -l 100 : 0 / 20
    -l 1000 : 16 / 20
    -l 10000 : 18 / 20
    -n 1 -l 1000 : 0 / 20

- Analysis:
  - In vector_add(), Thread 0 acquires v_dst (v1) then v_src (v2), while Thread 1 acquires v_dst (v2) then v_src (v1), forming a circular wait cycle when -d reverses the order.
  - Increasing -l increases the number of lock-acquisition windows where an untimely context switch triggers deadlock (low probability at -l 1, approaching 20/20 at -l 1000 and -l 10000).
  - With -n 1, only a single thread runs, so circular wait is impossible and 20/20 runs finish without deadlocking.

## Q4-Q10: Deadlock-Free Strategies & Performance Comparison (-l 100000 -d)
- Output:

    === Q5-Q10: Time in seconds (-l 100000 -d, median of 5) ===
    version                      | n=2 same | n=2 -p   | n=4 same | n=4 -p  
    vector-global-order          | 0.03     | 0.02     | 0.19     | 0.03    
    vector-try-wait              | 0.06     | 0.01     | 0.21     | 0.03    
    vector-avoid-hold-and-wait   | 0.02     | 0.02     | 0.06     | 0.03    
    vector-nolock                | 0.10     | 0.03     | 0.25     | 0.06

- Analysis:
  - **vector-global-order (Lock Ordering):** Enforces a consistent address-based lock acquisition order (v_src vs. v_dst), breaking circular wait with minimal overhead and scaling cleanly with -p (per-thread disjoint vectors).
  - **vector-try-wait (No-Preemption / pthread_mutex_trylock):** Releases the first lock and retries if the second lock is busy. Under heavy contention on shared vectors (n=4 same), livelock-like retry loops degrade throughput sharply compared to n=4 -p.
  - **vector-avoid-hold-and-wait (Global Guard Lock):** Acquires a global lock before locking both vectors, eliminating hold-and-wait. However, the global lock serializes critical-section entry, preventing -p from improving parallel speedup.
  - **vector-nolock (Lock-Free Atomic fetch_and_add):** Replaces per-vector mutexes with hardware atomic increments, avoiding deadlock entirely, though cache-line bouncing on shared vectors (same) still incurs higher latency than disjoint vectors (-p).
