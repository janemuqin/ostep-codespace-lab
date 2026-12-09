# COMP312 Operating Systems — Chapter 37 Homework (Hard Disk Drives — disk.py)
- **Student:** 순티엔 (SUN TIAN)
- **Student ID:** 23215198

---

## Q1–Q5: Seek/Rotation/Transfer Calculation & SSTF vs. SATF
- Output:

    === Q1: -a 7,30,8 (FIFO) ===
    OPTIONS seed 0
    OPTIONS addr 7,30,8
    OPTIONS addrDesc 5,-1,0
    OPTIONS seekSpeed 1
    OPTIONS rotateSpeed 1
    OPTIONS skew 0
    OPTIONS window -1
    OPTIONS policy FIFO
    OPTIONS compute True
    OPTIONS graphics False
    OPTIONS zoning 30,30,30
    OPTIONS lateAddr -1
    OPTIONS lateAddrDesc 0,-1,0
    
    z 0 30
    z 1 30
    z 2 30
    0 30 0
    0 30 1
    0 30 2
    0 30 3
    0 30 4
    0 30 5
    0 30 6
    0 30 7
    0 30 8
    0 30 9
    0 30 10
    0 30 11
    1 0 30 12
    1 0 30 13
    1 0 30 14
    1 0 30 15
    1 0 30 16
    1 0 30 17
    1 0 30 18
    1 0 30 19
    1 0 30 20
    1 0 30 21
    1 0 30 22
    1 0 30 23
    2 0 30 24
    2 0 30 25
    2 0 30 26
    2 0 30 27
    2 0 30 28
    2 0 30 29
    2 0 30 30
    2 0 30 31
    2 0 30 32
    2 0 30 33
    2 0 30 34
    2 0 30 35
    REQUESTS [7, 30, 8]
    
    Block:   7  Seek:  0  Rotate: 15  Transfer: 30  Total:  45
    Block:  30  Seek: 80  Rotate:220  Transfer: 30  Total: 330
    Block:   8  Seek: 80  Rotate:310  Transfer: 30  Total: 420
    
    TOTALS      Seek:160  Rotate:545  Transfer: 90  Total: 795
    
    === Q4-5a: -a 7,30,8 (SSTF vs SATF) ===
    OPTIONS seed 0
    OPTIONS addr 7,30,8
    OPTIONS addrDesc 5,-1,0
    OPTIONS seekSpeed 1
    OPTIONS rotateSpeed 1
    OPTIONS skew 0
    OPTIONS window -1
    OPTIONS policy SSTF
    OPTIONS compute True
    OPTIONS graphics False
    OPTIONS zoning 30,30,30
    OPTIONS lateAddr -1
    OPTIONS lateAddrDesc 0,-1,0
    
    z 0 30
    z 1 30
    z 2 30
    0 30 0
    0 30 1
    0 30 2
    0 30 3
    0 30 4
    0 30 5
    0 30 6
    0 30 7
    0 30 8
    0 30 9
    0 30 10
    0 30 11
    1 0 30 12
    1 0 30 13
    1 0 30 14
    1 0 30 15
    1 0 30 16
    1 0 30 17
    1 0 30 18
    1 0 30 19
    1 0 30 20
    1 0 30 21
    1 0 30 22
    1 0 30 23
    2 0 30 24
    2 0 30 25
    2 0 30 26
    2 0 30 27
    2 0 30 28
    2 0 30 29
    2 0 30 30
    2 0 30 31
    2 0 30 32
    2 0 30 33
    2 0 30 34
    2 0 30 35
    REQUESTS [7, 30, 8]
    
    Block:   7  Seek:  0  Rotate: 15  Transfer: 30  Total:  45
    Block:   8  Seek:  0  Rotate:  0  Transfer: 30  Total:  30
    Block:  30  Seek: 80  Rotate:190  Transfer: 30  Total: 300
    
    TOTALS      Seek: 80  Rotate:205  Transfer: 90  Total: 375
    
    OPTIONS seed 0
    OPTIONS addr 7,30,8
    OPTIONS addrDesc 5,-1,0
    OPTIONS seekSpeed 1
    OPTIONS rotateSpeed 1
    OPTIONS skew 0
    OPTIONS window -1
    OPTIONS policy SATF
    OPTIONS compute True
    OPTIONS graphics False
    OPTIONS zoning 30,30,30
    OPTIONS lateAddr -1
    OPTIONS lateAddrDesc 0,-1,0
    
    z 0 30
    z 1 30
    z 2 30
    0 30 0
    0 30 1
    0 30 2
    0 30 3
    0 30 4
    0 30 5
    0 30 6
    0 30 7
    0 30 8
    0 30 9
    0 30 10
    0 30 11
    1 0 30 12
    1 0 30 13
    1 0 30 14
    1 0 30 15
    1 0 30 16
    1 0 30 17
    1 0 30 18
    1 0 30 19
    1 0 30 20
    1 0 30 21
    1 0 30 22
    1 0 30 23
    2 0 30 24
    2 0 30 25
    2 0 30 26
    2 0 30 27
    2 0 30 28
    2 0 30 29
    2 0 30 30
    2 0 30 31
    2 0 30 32
    2 0 30 33
    2 0 30 34
    2 0 30 35
    REQUESTS [7, 30, 8]
    
    Block:   7  Seek:  0  Rotate: 15  Transfer: 30  Total:  45
    Block:   8  Seek:  0  Rotate:  0  Transfer: 30  Total:  30
    Block:  30  Seek: 80  Rotate:190  Transfer: 30  Total: 300
    
    TOTALS      Seek: 80  Rotate:205  Transfer: 90  Total: 375
    
    === Q5b: SATF outperforms SSTF (-a 7,30,19) ===
    OPTIONS seed 0
    OPTIONS addr 7,30,19
    OPTIONS addrDesc 5,-1,0
    OPTIONS seekSpeed 1
    OPTIONS rotateSpeed 1
    OPTIONS skew 0
    OPTIONS window -1
    OPTIONS policy SSTF
    OPTIONS compute True
    OPTIONS graphics False
    OPTIONS zoning 30,30,30
    OPTIONS lateAddr -1
    OPTIONS lateAddrDesc 0,-1,0
    
    z 0 30
    z 1 30
    z 2 30
    0 30 0
    0 30 1
    0 30 2
    0 30 3
    0 30 4
    0 30 5
    0 30 6
    0 30 7
    0 30 8
    0 30 9
    0 30 10
    0 30 11
    1 0 30 12
    1 0 30 13
    1 0 30 14
    1 0 30 15
    1 0 30 16
    1 0 30 17
    1 0 30 18
    1 0 30 19
    1 0 30 20
    1 0 30 21
    1 0 30 22
    1 0 30 23
    2 0 30 24
    2 0 30 25
    2 0 30 26
    2 0 30 27
    2 0 30 28
    2 0 30 29
    2 0 30 30
    2 0 30 31
    2 0 30 32
    2 0 30 33
    2 0 30 34
    2 0 30 35
    REQUESTS [7, 30, 19]
    
    Block:   7  Seek:  0  Rotate: 15  Transfer: 30  Total:  45
    Block:  19  Seek: 40  Rotate:290  Transfer: 30  Total: 360
    Block:  30  Seek: 40  Rotate:260  Transfer: 30  Total: 330
    
    TOTALS      Seek: 80  Rotate:565  Transfer: 90  Total: 735
    
    OPTIONS seed 0
    OPTIONS addr 7,30,19
    OPTIONS addrDesc 5,-1,0
    OPTIONS seekSpeed 1
    OPTIONS rotateSpeed 1
    OPTIONS skew 0
    OPTIONS window -1
    OPTIONS policy SATF
    OPTIONS compute True
    OPTIONS graphics False
    OPTIONS zoning 30,30,30
    OPTIONS lateAddr -1
    OPTIONS lateAddrDesc 0,-1,0
    
    z 0 30
    z 1 30
    z 2 30
    0 30 0
    0 30 1
    0 30 2
    0 30 3
    0 30 4
    0 30 5
    0 30 6
    0 30 7
    0 30 8
    0 30 9
    0 30 10
    0 30 11
    1 0 30 12
    1 0 30 13
    1 0 30 14
    1 0 30 15
    1 0 30 16
    1 0 30 17
    1 0 30 18
    1 0 30 19
    1 0 30 20
    1 0 30 21
    1 0 30 22
    1 0 30 23
    2 0 30 24
    2 0 30 25
    2 0 30 26
    2 0 30 27
    2 0 30 28
    2 0 30 29
    2 0 30 30
    2 0 30 31
    2 0 30 32
    2 0 30 33
    2 0 30 34
    2 0 30 35
    REQUESTS [7, 30, 19]
    
    Block:   7  Seek:  0  Rotate: 15  Transfer: 30  Total:  45
    Block:  30  Seek: 80  Rotate:220  Transfer: 30  Total: 330
    Block:  19  Seek: 40  Rotate:320  Transfer: 30  Total: 390
    
    TOTALS      Seek:120  Rotate:555  Transfer: 90  Total: 765

- Analysis:
  - **Q1 (`-a 7,30,8`, FIFO):** Head starts at track 0, seeks to outer track for block 7, crosses inward to track 2 for block 30, then seeks back outward to track 0 for block 8, paying heavy rotational and seek penalties.
  - **Q4–Q5 (SSTF vs. SATF):** SSTF (Shortest Seek Time First) minimizes track distance alone and ignores rotational angle, whereas SATF (Shortest Access Time First) evaluates combined `seek + rotation` latency. When two candidate tracks sit at similar seek distances (such as `-a 7,30,19`), SATF picks the sector arriving under the head sooner, outperforming SSTF.

## Q6 & Q9: Track Skew & Starvation Prevention (BSATF)
- Output:

    === Q6: Track Skew (-a 10,11,12,13: -o 0 vs -o 2) ===
    OPTIONS seed 0
    OPTIONS addr 10,11,12,13
    OPTIONS addrDesc 5,-1,0
    OPTIONS seekSpeed 1
    OPTIONS rotateSpeed 1
    OPTIONS skew 0
    OPTIONS window -1
    OPTIONS policy FIFO
    OPTIONS compute True
    OPTIONS graphics False
    OPTIONS zoning 30,30,30
    OPTIONS lateAddr -1
    OPTIONS lateAddrDesc 0,-1,0
    
    z 0 30
    z 1 30
    z 2 30
    0 30 0
    0 30 1
    0 30 2
    0 30 3
    0 30 4
    0 30 5
    0 30 6
    0 30 7
    0 30 8
    0 30 9
    0 30 10
    0 30 11
    1 0 30 12
    1 0 30 13
    1 0 30 14
    1 0 30 15
    1 0 30 16
    1 0 30 17
    1 0 30 18
    1 0 30 19
    1 0 30 20
    1 0 30 21
    1 0 30 22
    1 0 30 23
    2 0 30 24
    2 0 30 25
    2 0 30 26
    2 0 30 27
    2 0 30 28
    2 0 30 29
    2 0 30 30
    2 0 30 31
    2 0 30 32
    2 0 30 33
    2 0 30 34
    2 0 30 35
    REQUESTS [10, 11, 12, 13]
    
    Block:  10  Seek:  0  Rotate:105  Transfer: 30  Total: 135
    Block:  11  Seek:  0  Rotate:  0  Transfer: 30  Total:  30
    Block:  12  Seek: 40  Rotate:320  Transfer: 30  Total: 390
    Block:  13  Seek:  0  Rotate:  0  Transfer: 30  Total:  30
    
    TOTALS      Seek: 40  Rotate:425  Transfer:120  Total: 585
    
    OPTIONS seed 0
    OPTIONS addr 10,11,12,13
    OPTIONS addrDesc 5,-1,0
    OPTIONS seekSpeed 1
    OPTIONS rotateSpeed 1
    OPTIONS skew 2
    OPTIONS window -1
    OPTIONS policy FIFO
    OPTIONS compute True
    OPTIONS graphics False
    OPTIONS zoning 30,30,30
    OPTIONS lateAddr -1
    OPTIONS lateAddrDesc 0,-1,0
    
    z 0 30
    z 1 30
    z 2 30
    0 30 0
    0 30 1
    0 30 2
    0 30 3
    0 30 4
    0 30 5
    0 30 6
    0 30 7
    0 30 8
    0 30 9
    0 30 10
    0 30 11
    1 2 30 12
    1 2 30 13
    1 2 30 14
    1 2 30 15
    1 2 30 16
    1 2 30 17
    1 2 30 18
    1 2 30 19
    1 2 30 20
    1 2 30 21
    1 2 30 22
    1 2 30 23
    2 4 30 24
    2 4 30 25
    2 4 30 26
    2 4 30 27
    2 4 30 28
    2 4 30 29
    2 4 30 30
    2 4 30 31
    2 4 30 32
    2 4 30 33
    2 4 30 34
    2 4 30 35
    REQUESTS [10, 11, 12, 13]
    
    Block:  10  Seek:  0  Rotate:105  Transfer: 30  Total: 135
    Block:  11  Seek:  0  Rotate:  0  Transfer: 30  Total:  30
    Block:  12  Seek: 40  Rotate: 20  Transfer: 30  Total:  90
    Block:  13  Seek:  0  Rotate:  0  Transfer: 30  Total:  30
    
    TOTALS      Seek: 40  Rotate:125  Transfer:120  Total: 285
    
    === Q9: Starvation under SATF vs BSATF (-w 4) ===
    OPTIONS seed 0
    OPTIONS addr 30,6,7,8,9,10,11
    OPTIONS addrDesc 5,-1,0
    OPTIONS seekSpeed 1
    OPTIONS rotateSpeed 1
    OPTIONS skew 0
    OPTIONS window -1
    OPTIONS policy SATF
    OPTIONS compute True
    OPTIONS graphics False
    OPTIONS zoning 30,30,30
    OPTIONS lateAddr -1
    OPTIONS lateAddrDesc 0,-1,0
    
    z 0 30
    z 1 30
    z 2 30
    0 30 0
    0 30 1
    0 30 2
    0 30 3
    0 30 4
    0 30 5
    0 30 6
    0 30 7
    0 30 8
    0 30 9
    0 30 10
    0 30 11
    1 0 30 12
    1 0 30 13
    1 0 30 14
    1 0 30 15
    1 0 30 16
    1 0 30 17
    1 0 30 18
    1 0 30 19
    1 0 30 20
    1 0 30 21
    1 0 30 22
    1 0 30 23
    2 0 30 24
    2 0 30 25
    2 0 30 26
    2 0 30 27
    2 0 30 28
    2 0 30 29
    2 0 30 30
    2 0 30 31
    2 0 30 32
    2 0 30 33
    2 0 30 34
    2 0 30 35
    REQUESTS [30, 6, 7, 8, 9, 10, 11]
    
    Block:   7  Seek:  0  Rotate: 15  Transfer: 30  Total:  45
    Block:   8  Seek:  0  Rotate:  0  Transfer: 30  Total:  30
    Block:   9  Seek:  0  Rotate:  0  Transfer: 30  Total:  30
    Block:  10  Seek:  0  Rotate:  0  Transfer: 30  Total:  30
    Block:  11  Seek:  0  Rotate:  0  Transfer: 30  Total:  30
    Block:  30  Seek: 80  Rotate:100  Transfer: 30  Total: 210
    Block:   6  Seek: 80  Rotate:250  Transfer: 30  Total: 360
    
    TOTALS      Seek:160  Rotate:365  Transfer:210  Total: 735
    
    OPTIONS seed 0
    OPTIONS addr 30,6,7,8,9,10,11
    OPTIONS addrDesc 5,-1,0
    OPTIONS seekSpeed 1
    OPTIONS rotateSpeed 1
    OPTIONS skew 0
    OPTIONS window 4
    OPTIONS policy BSATF
    OPTIONS compute True
    OPTIONS graphics False
    OPTIONS zoning 30,30,30
    OPTIONS lateAddr -1
    OPTIONS lateAddrDesc 0,-1,0
    
    z 0 30
    z 1 30
    z 2 30
    0 30 0
    0 30 1
    0 30 2
    0 30 3
    0 30 4
    0 30 5
    0 30 6
    0 30 7
    0 30 8
    0 30 9
    0 30 10
    0 30 11
    1 0 30 12
    1 0 30 13
    1 0 30 14
    1 0 30 15
    1 0 30 16
    1 0 30 17
    1 0 30 18
    1 0 30 19
    1 0 30 20
    1 0 30 21
    1 0 30 22
    1 0 30 23
    2 0 30 24
    2 0 30 25
    2 0 30 26
    2 0 30 27
    2 0 30 28
    2 0 30 29
    2 0 30 30
    2 0 30 31
    2 0 30 32
    2 0 30 33
    2 0 30 34
    2 0 30 35
    REQUESTS [30, 6, 7, 8, 9, 10, 11]
    
    Block:   7  Seek:  0  Rotate: 15  Transfer: 30  Total:  45
    Block:   8  Seek:  0  Rotate:  0  Transfer: 30  Total:  30
    Block:  30  Seek: 80  Rotate:190  Transfer: 30  Total: 300
    Block:   6  Seek: 80  Rotate:250  Transfer: 30  Total: 360
    Block:   9  Seek:  0  Rotate: 60  Transfer: 30  Total:  90
    Block:  10  Seek:  0  Rotate:  0  Transfer: 30  Total:  30
    Block:  11  Seek:  0  Rotate:  0  Transfer: 30  Total:  30
    
    TOTALS      Seek:160  Rotate:515  Transfer:210  Total: 885

- Analysis:
  - **Q6 (`-a 10,11,12,13`, Track Skew):** With default seek speed (`1` unit/track) and `40` units per track step (`30` units per sector), stepping across one track takes `40` time units (`1.33` sectors). Without skew (`-o 0`), the head misses block 12 right after reading block 11 and must wait nearly a full rotation; setting `-o 2` aligns the next track sector right as the seek finishes.
  - **Q9 (Starvation & BSATF):** Pure SATF repeatedly favors nearby outer-track requests (`6–11`), starving the distant inner-track request (`30`) until the end. Bounded SATF (`-p BSATF -w 4`) restricts scheduling to a fixed window of 4 requests at a time, guaranteeing bounded wait time while preserving intra-window SATF efficiency.
