# COMP312 Operating Systems — Chapter 40 Homework (File System Implementation — vsfs.py)
- **Student:** 순티엔 (SUN TIAN)
- **Student ID:** 23215198

---

## Q1 & Q2: Operation Inference & Allocator Behavior (Seeds 17–24)
- Output:

    === Q1: Seeds 17-20 (Identify operations) ===
    --- Seed 17 ---
    ARG seed 17
    ARG numInodes 8
    ARG numData 8
    ARG numRequests 10
    ARG reverse False
    ARG printFinal False
    
    Initial state
    
    inode bitmap  10000000
    inodes       [d a:0 r:2][][][][][][][]
    data bitmap   10000000
    data         [(.,0) (..,0)][][][][][][][]
    
    mkdir("/u");
    
    inode bitmap  11000000
    inodes       [d a:0 r:3][d a:1 r:2][][][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (u,1)][(.,1) (..,0)][][][][][][]
    
    creat("/a");
    
    inode bitmap  11100000
    inodes       [d a:0 r:3][d a:1 r:2][f a:-1 r:1][][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (u,1) (a,2)][(.,1) (..,0)][][][][][][]
    
    unlink("/a");
    
    inode bitmap  11000000
    inodes       [d a:0 r:3][d a:1 r:2][][][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (u,1)][(.,1) (..,0)][][][][][][]
    
    mkdir("/z");
    
    inode bitmap  11100000
    inodes       [d a:0 r:4][d a:1 r:2][d a:2 r:2][][][][][]
    data bitmap   11100000
    data         [(.,0) (..,0) (u,1) (z,2)][(.,1) (..,0)][(.,2) (..,0)][][][][][]
    
    mkdir("/s");
    
    inode bitmap  11110000
    inodes       [d a:0 r:5][d a:1 r:2][d a:2 r:2][d a:3 r:2][][][][]
    data bitmap   11110000
    data         [(.,0) (..,0) (u,1) (z,2) (s,3)][(.,1) (..,0)][(.,2) (..,0)][(.,3) (..,0)][][][][]
    
    creat("/z/x");
    
    inode bitmap  11111000
    inodes       [d a:0 r:5][d a:1 r:2][d a:2 r:2][d a:3 r:2][f a:-1 r:1][][][]
    data bitmap   11110000
    data         [(.,0) (..,0) (u,1) (z,2) (s,3)][(.,1) (..,0)][(.,2) (..,0) (x,4)][(.,3) (..,0)][][][][]
    
    link("/z/x", "/u/b");
    
    inode bitmap  11111000
    inodes       [d a:0 r:5][d a:1 r:2][d a:2 r:2][d a:3 r:2][f a:-1 r:2][][][]
    data bitmap   11110000
    data         [(.,0) (..,0) (u,1) (z,2) (s,3)][(.,1) (..,0) (b,4)][(.,2) (..,0) (x,4)][(.,3) (..,0)][][][][]
    
    unlink("/u/b");
    
    inode bitmap  11111000
    inodes       [d a:0 r:5][d a:1 r:2][d a:2 r:2][d a:3 r:2][f a:-1 r:1][][][]
    data bitmap   11110000
    data         [(.,0) (..,0) (u,1) (z,2) (s,3)][(.,1) (..,0)][(.,2) (..,0) (x,4)][(.,3) (..,0)][][][][]
    
    fd=open("/z/x", O_WRONLY|O_APPEND); write(fd, buf, BLOCKSIZE); close(fd);
    
    inode bitmap  11111000
    inodes       [d a:0 r:5][d a:1 r:2][d a:2 r:2][d a:3 r:2][f a:4 r:1][][][]
    data bitmap   11111000
    data         [(.,0) (..,0) (u,1) (z,2) (s,3)][(.,1) (..,0)][(.,2) (..,0) (x,4)][(.,3) (..,0)][v][][][]
    
    creat("/u/b");
    
    inode bitmap  11111100
    inodes       [d a:0 r:5][d a:1 r:2][d a:2 r:2][d a:3 r:2][f a:4 r:1][f a:-1 r:1][][]
    data bitmap   11111000
    data         [(.,0) (..,0) (u,1) (z,2) (s,3)][(.,1) (..,0) (b,5)][(.,2) (..,0) (x,4)][(.,3) (..,0)][v][][][]
    
    --- Seed 18 ---
    ARG seed 18
    ARG numInodes 8
    ARG numData 8
    ARG numRequests 10
    ARG reverse False
    ARG printFinal False
    
    Initial state
    
    inode bitmap  10000000
    inodes       [d a:0 r:2][][][][][][][]
    data bitmap   10000000
    data         [(.,0) (..,0)][][][][][][][]
    
    mkdir("/f");
    
    inode bitmap  11000000
    inodes       [d a:0 r:3][d a:1 r:2][][][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (f,1)][(.,1) (..,0)][][][][][][]
    
    creat("/s");
    
    inode bitmap  11100000
    inodes       [d a:0 r:3][d a:1 r:2][f a:-1 r:1][][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (f,1) (s,2)][(.,1) (..,0)][][][][][][]
    
    mkdir("/h");
    
    inode bitmap  11110000
    inodes       [d a:0 r:4][d a:1 r:2][f a:-1 r:1][d a:2 r:2][][][][]
    data bitmap   11100000
    data         [(.,0) (..,0) (f,1) (s,2) (h,3)][(.,1) (..,0)][(.,3) (..,0)][][][][][]
    
    fd=open("/s", O_WRONLY|O_APPEND); write(fd, buf, BLOCKSIZE); close(fd);
    
    inode bitmap  11110000
    inodes       [d a:0 r:4][d a:1 r:2][f a:3 r:1][d a:2 r:2][][][][]
    data bitmap   11110000
    data         [(.,0) (..,0) (f,1) (s,2) (h,3)][(.,1) (..,0)][(.,3) (..,0)][f][][][][]
    
    creat("/f/o");
    
    inode bitmap  11111000
    inodes       [d a:0 r:4][d a:1 r:2][f a:3 r:1][d a:2 r:2][f a:-1 r:1][][][]
    data bitmap   11110000
    data         [(.,0) (..,0) (f,1) (s,2) (h,3)][(.,1) (..,0) (o,4)][(.,3) (..,0)][f][][][][]
    
    creat("/c");
    
    inode bitmap  11111100
    inodes       [d a:0 r:4][d a:1 r:2][f a:3 r:1][d a:2 r:2][f a:-1 r:1][f a:-1 r:1][][]
    data bitmap   11110000
    data         [(.,0) (..,0) (f,1) (s,2) (h,3) (c,5)][(.,1) (..,0) (o,4)][(.,3) (..,0)][f][][][][]
    
    unlink("/c");
    
    inode bitmap  11111000
    inodes       [d a:0 r:4][d a:1 r:2][f a:3 r:1][d a:2 r:2][f a:-1 r:1][][][]
    data bitmap   11110000
    data         [(.,0) (..,0) (f,1) (s,2) (h,3)][(.,1) (..,0) (o,4)][(.,3) (..,0)][f][][][][]
    
    fd=open("/f/o", O_WRONLY|O_APPEND); write(fd, buf, BLOCKSIZE); close(fd);
    
    inode bitmap  11111000
    inodes       [d a:0 r:4][d a:1 r:2][f a:3 r:1][d a:2 r:2][f a:4 r:1][][][]
    data bitmap   11111000
    data         [(.,0) (..,0) (f,1) (s,2) (h,3)][(.,1) (..,0) (o,4)][(.,3) (..,0)][f][q][][][]
    
    unlink("/s");
    
    inode bitmap  11011000
    inodes       [d a:0 r:4][d a:1 r:2][][d a:2 r:2][f a:4 r:1][][][]
    data bitmap   11101000
    data         [(.,0) (..,0) (f,1) (h,3)][(.,1) (..,0) (o,4)][(.,3) (..,0)][][q][][][]
    
    unlink("/f/o");
    
    inode bitmap  11010000
    inodes       [d a:0 r:4][d a:1 r:2][][d a:2 r:2][][][][]
    data bitmap   11100000
    data         [(.,0) (..,0) (f,1) (h,3)][(.,1) (..,0)][(.,3) (..,0)][][][][][]
    
    --- Seed 19 ---
    ARG seed 19
    ARG numInodes 8
    ARG numData 8
    ARG numRequests 10
    ARG reverse False
    ARG printFinal False
    
    Initial state
    
    inode bitmap  10000000
    inodes       [d a:0 r:2][][][][][][][]
    data bitmap   10000000
    data         [(.,0) (..,0)][][][][][][][]
    
    creat("/k");
    
    inode bitmap  11000000
    inodes       [d a:0 r:2][f a:-1 r:1][][][][][][]
    data bitmap   10000000
    data         [(.,0) (..,0) (k,1)][][][][][][][]
    
    creat("/g");
    
    inode bitmap  11100000
    inodes       [d a:0 r:2][f a:-1 r:1][f a:-1 r:1][][][][][]
    data bitmap   10000000
    data         [(.,0) (..,0) (k,1) (g,2)][][][][][][][]
    
    fd=open("/k", O_WRONLY|O_APPEND); write(fd, buf, BLOCKSIZE); close(fd);
    
    inode bitmap  11100000
    inodes       [d a:0 r:2][f a:1 r:1][f a:-1 r:1][][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (k,1) (g,2)][g][][][][][][]
    
    link("/k", "/b");
    
    inode bitmap  11100000
    inodes       [d a:0 r:2][f a:1 r:2][f a:-1 r:1][][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (k,1) (g,2) (b,1)][g][][][][][][]
    
    link("/b", "/t");
    
    inode bitmap  11100000
    inodes       [d a:0 r:2][f a:1 r:3][f a:-1 r:1][][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (k,1) (g,2) (b,1) (t,1)][g][][][][][][]
    
    unlink("/k");
    
    inode bitmap  11100000
    inodes       [d a:0 r:2][f a:1 r:2][f a:-1 r:1][][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (g,2) (b,1) (t,1)][g][][][][][][]
    
    mkdir("/r");
    
    inode bitmap  11110000
    inodes       [d a:0 r:3][f a:1 r:2][f a:-1 r:1][d a:2 r:2][][][][]
    data bitmap   11100000
    data         [(.,0) (..,0) (g,2) (b,1) (t,1) (r,3)][g][(.,3) (..,0)][][][][][]
    
    mkdir("/p");
    
    inode bitmap  11111000
    inodes       [d a:0 r:4][f a:1 r:2][f a:-1 r:1][d a:2 r:2][d a:3 r:2][][][]
    data bitmap   11110000
    data         [(.,0) (..,0) (g,2) (b,1) (t,1) (r,3) (p,4)][g][(.,3) (..,0)][(.,4) (..,0)][][][][]
    
    mkdir("/r/d");
    
    inode bitmap  11111100
    inodes       [d a:0 r:4][f a:1 r:2][f a:-1 r:1][d a:2 r:3][d a:3 r:2][d a:4 r:2][][]
    data bitmap   11111000
    data         [(.,0) (..,0) (g,2) (b,1) (t,1) (r,3) (p,4)][g][(.,3) (..,0) (d,5)][(.,4) (..,0)][(.,5) (..,3)][][][]
    
    link("/g", "/s");
    
    inode bitmap  11111100
    inodes       [d a:0 r:4][f a:1 r:2][f a:-1 r:2][d a:2 r:3][d a:3 r:2][d a:4 r:2][][]
    data bitmap   11111000
    data         [(.,0) (..,0) (g,2) (b,1) (t,1) (r,3) (p,4) (s,2)][g][(.,3) (..,0) (d,5)][(.,4) (..,0)][(.,5) (..,3)][][][]
    
    --- Seed 20 ---
    ARG seed 20
    ARG numInodes 8
    ARG numData 8
    ARG numRequests 10
    ARG reverse False
    ARG printFinal False
    
    Initial state
    
    inode bitmap  10000000
    inodes       [d a:0 r:2][][][][][][][]
    data bitmap   10000000
    data         [(.,0) (..,0)][][][][][][][]
    
    creat("/x");
    
    inode bitmap  11000000
    inodes       [d a:0 r:2][f a:-1 r:1][][][][][][]
    data bitmap   10000000
    data         [(.,0) (..,0) (x,1)][][][][][][][]
    
    fd=open("/x", O_WRONLY|O_APPEND); write(fd, buf, BLOCKSIZE); close(fd);
    
    inode bitmap  11000000
    inodes       [d a:0 r:2][f a:1 r:1][][][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (x,1)][x][][][][][][]
    
    creat("/k");
    
    inode bitmap  11100000
    inodes       [d a:0 r:2][f a:1 r:1][f a:-1 r:1][][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (x,1) (k,2)][x][][][][][][]
    
    creat("/y");
    
    inode bitmap  11110000
    inodes       [d a:0 r:2][f a:1 r:1][f a:-1 r:1][f a:-1 r:1][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (x,1) (k,2) (y,3)][x][][][][][][]
    
    unlink("/x");
    
    inode bitmap  10110000
    inodes       [d a:0 r:2][][f a:-1 r:1][f a:-1 r:1][][][][]
    data bitmap   10000000
    data         [(.,0) (..,0) (k,2) (y,3)][][][][][][][]
    
    unlink("/y");
    
    inode bitmap  10100000
    inodes       [d a:0 r:2][][f a:-1 r:1][][][][][]
    data bitmap   10000000
    data         [(.,0) (..,0) (k,2)][][][][][][][]
    
    unlink("/k");
    
    inode bitmap  10000000
    inodes       [d a:0 r:2][][][][][][][]
    data bitmap   10000000
    data         [(.,0) (..,0)][][][][][][][]
    
    creat("/p");
    
    inode bitmap  11000000
    inodes       [d a:0 r:2][f a:-1 r:1][][][][][][]
    data bitmap   10000000
    data         [(.,0) (..,0) (p,1)][][][][][][][]
    
    fd=open("/p", O_WRONLY|O_APPEND); write(fd, buf, BLOCKSIZE); close(fd);
    
    inode bitmap  11000000
    inodes       [d a:0 r:2][f a:1 r:1][][][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (p,1)][e][][][][][][]
    
    link("/p", "/s");
    
    inode bitmap  11000000
    inodes       [d a:0 r:2][f a:1 r:2][][][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (p,1) (s,1)][e][][][][][][]
    
    === Q2: Seeds 21-24 with -r (Allocator preference) ===
    --- Seed 21 (-r) ---
    ARG seed 21
    ARG numInodes 8
    ARG numData 8
    ARG numRequests 10
    ARG reverse True
    ARG printFinal False
    
    Initial state
    
    inode bitmap  10000000
    inodes       [d a:0 r:2][][][][][][][]
    data bitmap   10000000
    data         [(.,0) (..,0)][][][][][][][]
    
    mkdir("/o");
    
    inode bitmap  11000000
    inodes       [d a:0 r:3][d a:1 r:2][][][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (o,1)][(.,1) (..,0)][][][][][][]
    
    creat("/b");
    
    inode bitmap  11100000
    inodes       [d a:0 r:3][d a:1 r:2][f a:-1 r:1][][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (o,1) (b,2)][(.,1) (..,0)][][][][][][]
    
    creat("/o/q");
    
    inode bitmap  11110000
    inodes       [d a:0 r:3][d a:1 r:2][f a:-1 r:1][f a:-1 r:1][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (o,1) (b,2)][(.,1) (..,0) (q,3)][][][][][][]
    
    fd=open("/b", O_WRONLY|O_APPEND); write(fd, buf, BLOCKSIZE); close(fd);
    
    inode bitmap  11110000
    inodes       [d a:0 r:3][d a:1 r:2][f a:2 r:1][f a:-1 r:1][][][][]
    data bitmap   11100000
    data         [(.,0) (..,0) (o,1) (b,2)][(.,1) (..,0) (q,3)][m][][][][][]
    
    fd=open("/o/q", O_WRONLY|O_APPEND); write(fd, buf, BLOCKSIZE); close(fd);
    
    inode bitmap  11110000
    inodes       [d a:0 r:3][d a:1 r:2][f a:2 r:1][f a:3 r:1][][][][]
    data bitmap   11110000
    data         [(.,0) (..,0) (o,1) (b,2)][(.,1) (..,0) (q,3)][m][j][][][][]
    
    creat("/o/j");
    
    inode bitmap  11111000
    inodes       [d a:0 r:3][d a:1 r:2][f a:2 r:1][f a:3 r:1][f a:-1 r:1][][][]
    data bitmap   11110000
    data         [(.,0) (..,0) (o,1) (b,2)][(.,1) (..,0) (q,3) (j,4)][m][j][][][][]
    
    unlink("/b");
    
    inode bitmap  11011000
    inodes       [d a:0 r:3][d a:1 r:2][][f a:3 r:1][f a:-1 r:1][][][]
    data bitmap   11010000
    data         [(.,0) (..,0) (o,1)][(.,1) (..,0) (q,3) (j,4)][][j][][][][]
    
    fd=open("/o/j", O_WRONLY|O_APPEND); write(fd, buf, BLOCKSIZE); close(fd);
    
    inode bitmap  11011000
    inodes       [d a:0 r:3][d a:1 r:2][][f a:3 r:1][f a:2 r:1][][][]
    data bitmap   11110000
    data         [(.,0) (..,0) (o,1)][(.,1) (..,0) (q,3) (j,4)][g][j][][][][]
    
    creat("/o/x");
    
    inode bitmap  11111000
    inodes       [d a:0 r:3][d a:1 r:2][f a:-1 r:1][f a:3 r:1][f a:2 r:1][][][]
    data bitmap   11110000
    data         [(.,0) (..,0) (o,1)][(.,1) (..,0) (q,3) (j,4) (x,2)][g][j][][][][]
    
    mkdir("/o/t");
    
    inode bitmap  11111100
    inodes       [d a:0 r:3][d a:1 r:3][f a:-1 r:1][f a:3 r:1][f a:2 r:1][d a:4 r:2][][]
    data bitmap   11111000
    data         [(.,0) (..,0) (o,1)][(.,1) (..,0) (q,3) (j,4) (x,2) (t,5)][g][j][(.,5) (..,1)][][][]
    
    --- Seed 22 (-r) ---
    ARG seed 22
    ARG numInodes 8
    ARG numData 8
    ARG numRequests 10
    ARG reverse True
    ARG printFinal False
    
    Initial state
    
    inode bitmap  10000000
    inodes       [d a:0 r:2][][][][][][][]
    data bitmap   10000000
    data         [(.,0) (..,0)][][][][][][][]
    
    creat("/z");
    
    inode bitmap  11000000
    inodes       [d a:0 r:2][f a:-1 r:1][][][][][][]
    data bitmap   10000000
    data         [(.,0) (..,0) (z,1)][][][][][][][]
    
    fd=open("/z", O_WRONLY|O_APPEND); write(fd, buf, BLOCKSIZE); close(fd);
    
    inode bitmap  11000000
    inodes       [d a:0 r:2][f a:1 r:1][][][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (z,1)][q][][][][][][]
    
    unlink("/z");
    
    inode bitmap  10000000
    inodes       [d a:0 r:2][][][][][][][]
    data bitmap   10000000
    data         [(.,0) (..,0)][][][][][][][]
    
    creat("/y");
    
    inode bitmap  11000000
    inodes       [d a:0 r:2][f a:-1 r:1][][][][][][]
    data bitmap   10000000
    data         [(.,0) (..,0) (y,1)][][][][][][][]
    
    link("/y", "/s");
    
    inode bitmap  11000000
    inodes       [d a:0 r:2][f a:-1 r:2][][][][][][]
    data bitmap   10000000
    data         [(.,0) (..,0) (y,1) (s,1)][][][][][][][]
    
    creat("/e");
    
    inode bitmap  11100000
    inodes       [d a:0 r:2][f a:-1 r:2][f a:-1 r:1][][][][][]
    data bitmap   10000000
    data         [(.,0) (..,0) (y,1) (s,1) (e,2)][][][][][][][]
    
    creat("/u");
    
    inode bitmap  11110000
    inodes       [d a:0 r:2][f a:-1 r:2][f a:-1 r:1][f a:-1 r:1][][][][]
    data bitmap   10000000
    data         [(.,0) (..,0) (y,1) (s,1) (e,2) (u,3)][][][][][][][]
    
    creat("/q");
    
    inode bitmap  11111000
    inodes       [d a:0 r:2][f a:-1 r:2][f a:-1 r:1][f a:-1 r:1][f a:-1 r:1][][][]
    data bitmap   10000000
    data         [(.,0) (..,0) (y,1) (s,1) (e,2) (u,3) (q,4)][][][][][][][]
    
    fd=open("/q", O_WRONLY|O_APPEND); write(fd, buf, BLOCKSIZE); close(fd);
    
    inode bitmap  11111000
    inodes       [d a:0 r:2][f a:-1 r:2][f a:-1 r:1][f a:-1 r:1][f a:1 r:1][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (y,1) (s,1) (e,2) (u,3) (q,4)][i][][][][][][]
    
    mkdir("/d");
    
    inode bitmap  11111100
    inodes       [d a:0 r:3][f a:-1 r:2][f a:-1 r:1][f a:-1 r:1][f a:1 r:1][d a:2 r:2][][]
    data bitmap   11100000
    data         [(.,0) (..,0) (y,1) (s,1) (e,2) (u,3) (q,4) (d,5)][i][(.,5) (..,0)][][][][][]
    
    --- Seed 23 (-r) ---
    ARG seed 23
    ARG numInodes 8
    ARG numData 8
    ARG numRequests 10
    ARG reverse True
    ARG printFinal False
    
    Initial state
    
    inode bitmap  10000000
    inodes       [d a:0 r:2][][][][][][][]
    data bitmap   10000000
    data         [(.,0) (..,0)][][][][][][][]
    
    mkdir("/c");
    
    inode bitmap  11000000
    inodes       [d a:0 r:3][d a:1 r:2][][][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (c,1)][(.,1) (..,0)][][][][][][]
    
    creat("/c/t");
    
    inode bitmap  11100000
    inodes       [d a:0 r:3][d a:1 r:2][f a:-1 r:1][][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (c,1)][(.,1) (..,0) (t,2)][][][][][][]
    
    unlink("/c/t");
    
    inode bitmap  11000000
    inodes       [d a:0 r:3][d a:1 r:2][][][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (c,1)][(.,1) (..,0)][][][][][][]
    
    creat("/c/q");
    
    inode bitmap  11100000
    inodes       [d a:0 r:3][d a:1 r:2][f a:-1 r:1][][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (c,1)][(.,1) (..,0) (q,2)][][][][][][]
    
    creat("/c/j");
    
    inode bitmap  11110000
    inodes       [d a:0 r:3][d a:1 r:2][f a:-1 r:1][f a:-1 r:1][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (c,1)][(.,1) (..,0) (q,2) (j,3)][][][][][][]
    
    link("/c/q", "/c/h");
    
    inode bitmap  11110000
    inodes       [d a:0 r:3][d a:1 r:2][f a:-1 r:2][f a:-1 r:1][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (c,1)][(.,1) (..,0) (q,2) (j,3) (h,2)][][][][][][]
    
    unlink("/c/h");
    
    inode bitmap  11110000
    inodes       [d a:0 r:3][d a:1 r:2][f a:-1 r:1][f a:-1 r:1][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (c,1)][(.,1) (..,0) (q,2) (j,3)][][][][][][]
    
    link("/c/q", "/r");
    
    inode bitmap  11110000
    inodes       [d a:0 r:3][d a:1 r:2][f a:-1 r:2][f a:-1 r:1][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (c,1) (r,2)][(.,1) (..,0) (q,2) (j,3)][][][][][][]
    
    fd=open("/c/q", O_WRONLY|O_APPEND); write(fd, buf, BLOCKSIZE); close(fd);
    
    inode bitmap  11110000
    inodes       [d a:0 r:3][d a:1 r:2][f a:2 r:2][f a:-1 r:1][][][][]
    data bitmap   11100000
    data         [(.,0) (..,0) (c,1) (r,2)][(.,1) (..,0) (q,2) (j,3)][v][][][][][]
    
    creat("/g");
    
    inode bitmap  11111000
    inodes       [d a:0 r:3][d a:1 r:2][f a:2 r:2][f a:-1 r:1][f a:-1 r:1][][][]
    data bitmap   11100000
    data         [(.,0) (..,0) (c,1) (r,2) (g,4)][(.,1) (..,0) (q,2) (j,3)][v][][][][][]
    
    --- Seed 24 (-r) ---
    ARG seed 24
    ARG numInodes 8
    ARG numData 8
    ARG numRequests 10
    ARG reverse True
    ARG printFinal False
    
    Initial state
    
    inode bitmap  10000000
    inodes       [d a:0 r:2][][][][][][][]
    data bitmap   10000000
    data         [(.,0) (..,0)][][][][][][][]
    
    mkdir("/z");
    
    inode bitmap  11000000
    inodes       [d a:0 r:3][d a:1 r:2][][][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (z,1)][(.,1) (..,0)][][][][][][]
    
    creat("/z/t");
    
    inode bitmap  11100000
    inodes       [d a:0 r:3][d a:1 r:2][f a:-1 r:1][][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (z,1)][(.,1) (..,0) (t,2)][][][][][][]
    
    creat("/z/z");
    
    inode bitmap  11110000
    inodes       [d a:0 r:3][d a:1 r:2][f a:-1 r:1][f a:-1 r:1][][][][]
    data bitmap   11000000
    data         [(.,0) (..,0) (z,1)][(.,1) (..,0) (t,2) (z,3)][][][][][][]
    
    fd=open("/z/z", O_WRONLY|O_APPEND); write(fd, buf, BLOCKSIZE); close(fd);
    
    inode bitmap  11110000
    inodes       [d a:0 r:3][d a:1 r:2][f a:-1 r:1][f a:2 r:1][][][][]
    data bitmap   11100000
    data         [(.,0) (..,0) (z,1)][(.,1) (..,0) (t,2) (z,3)][y][][][][][]
    
    creat("/y");
    
    inode bitmap  11111000
    inodes       [d a:0 r:3][d a:1 r:2][f a:-1 r:1][f a:2 r:1][f a:-1 r:1][][][]
    data bitmap   11100000
    data         [(.,0) (..,0) (z,1) (y,4)][(.,1) (..,0) (t,2) (z,3)][y][][][][][]
    
    fd=open("/y", O_WRONLY|O_APPEND); write(fd, buf, BLOCKSIZE); close(fd);
    
    inode bitmap  11111000
    inodes       [d a:0 r:3][d a:1 r:2][f a:-1 r:1][f a:2 r:1][f a:3 r:1][][][]
    data bitmap   11110000
    data         [(.,0) (..,0) (z,1) (y,4)][(.,1) (..,0) (t,2) (z,3)][y][v][][][][]
    
    fd=open("/z/t", O_WRONLY|O_APPEND); write(fd, buf, BLOCKSIZE); close(fd);
    
    inode bitmap  11111000
    inodes       [d a:0 r:3][d a:1 r:2][f a:4 r:1][f a:2 r:1][f a:3 r:1][][][]
    data bitmap   11111000
    data         [(.,0) (..,0) (z,1) (y,4)][(.,1) (..,0) (t,2) (z,3)][y][v][h][][][]
    
    link("/y", "/x");
    
    inode bitmap  11111000
    inodes       [d a:0 r:3][d a:1 r:2][f a:4 r:1][f a:2 r:1][f a:3 r:2][][][]
    data bitmap   11111000
    data         [(.,0) (..,0) (z,1) (y,4) (x,4)][(.,1) (..,0) (t,2) (z,3)][y][v][h][][][]
    
    unlink("/x");
    
    inode bitmap  11111000
    inodes       [d a:0 r:3][d a:1 r:2][f a:4 r:1][f a:2 r:1][f a:3 r:1][][][]
    data bitmap   11111000
    data         [(.,0) (..,0) (z,1) (y,4)][(.,1) (..,0) (t,2) (z,3)][y][v][h][][][]
    
    mkdir("/z/w");
    
    inode bitmap  11111100
    inodes       [d a:0 r:3][d a:1 r:3][f a:4 r:1][f a:2 r:1][f a:3 r:1][d a:5 r:2][][]
    data bitmap   11111100
    data         [(.,0) (..,0) (z,1) (y,4)][(.,1) (..,0) (t,2) (z,3) (w,5)][y][v][h][(.,5) (..,1)][][]

- Analysis:
  - **Q1 (Seeds 17–20):** Each filesystem mutation maps deterministically to metadata/data changes: `creat()` sets a free inode bit (`[f a:-1 r:1]`) and appends a directory entry without allocating a data block; `mkdir()` allocates both a free inode (`[d a:X r:2]`) and a data block initialized with `.` and `..`; `open()+write()+close()` allocates a free data block (`a:X`) to an empty regular file; `link()` increments the target inode reference count (`r:2`) and adds a directory entry; `unlink()` removes the directory entry and decrements `r` (freeing the inode and data block when `r` drops to `0`).
  - **Q2 (Seeds 21–24 with `-r`):** Both the inode allocator and data-block allocator scan their respective bitmaps from index `0` upward and pick the lowest-numbered free bit (first-fit linear scan).

## Q3 & Q4: Extreme Resource Constraints (`-d 2` and `-i 2`, 100 Requests)
- Output:

    === Q3: Few data blocks (-d 2 -n 100) ===
    ARG seed 0
    ARG numInodes 8
    ARG numData 2
    ARG numRequests 100
    ARG reverse False
    ARG printFinal False
    
    Initial state
    
    inode bitmap  10000000
    inodes       [d a:0 r:2][][][][][][][]
    data bitmap   10
    data         [(.,0) (..,0)][]
    
    mkdir("/g");
    File system out of data blocks; rerun with more via command-line flag?
    === Q4: Few inodes (-i 2 -n 100) ===
    ARG seed 0
    ARG numInodes 2
    ARG numData 8
    ARG numRequests 100
    ARG reverse False
    ARG printFinal False
    
    Initial state
    
    inode bitmap  10
    inodes       [d a:0 r:2][]
    data bitmap   10000000
    data         [(.,0) (..,0)][][][][][][][]
    
    mkdir("/g");
    File system out of inodes; rerun with more via command-line flag?

- Analysis:
  - **Q3 (Only 2 Data Blocks `-d 2`):** The root directory `/` consumes block `0`, leaving only `1` free data block. Consequently, `mkdir()` (requires 1 data block) and `open()+write()+close()` (requires 1 data block) fail whenever that single block is occupied, whereas zero-length regular files (`creat()`) and hard links (`link()`) continue to succeed because they require only free inodes and entries inside the root directory block.
  - **Q4 (Only 2 Inodes `-i 2`):** The root directory consumes inode `0`, leaving only `1` free inode. At most one file or subdirectory can exist at any time; `creat()` and `mkdir()` fail whenever inode `1` is allocated, while `link()`, `unlink()`, and writing to the single existing file can still succeed until `unlink()` frees inode `1`.
