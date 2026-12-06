# COMP312 Operating Systems — Chapter 14 Homework (Memory API: `gdb` & `valgrind`)
- **Student:** 순티엔 (SUN TIAN)
- **Student ID:** 23215198

---

## Q1: 编写 `null.c`（将整数指针设为 `NULL` 后解引用），编译并运行会发生什么？
- Output:
  `Segmentation fault (core dumped)`
- Analysis:
  `NULL` 指向虚拟地址 `0x0`（受保护零页），解引用触发权限违例，内核发送 `SIGSEGV` 信号终止程序。

## Q2: 使用 `-g` 编译并在 `gdb` 下运行 `./null`，`gdb` 显示什么信息？
- Output:
  `Program received signal SIGSEGV, Segmentation fault.`
  `0x0000555555555161 in main () at hw/chapter14/null.c:5`
  `5        printf("%d\n", *p);`
- Analysis:
  `-g` 保留了调试符号，使 `gdb` 不仅捕获到 `SIGSEGV`，还能直接定位到出错文件 `null.c` 第 5 行。

## Q3: 使用 `valgrind --leak-check=yes ./null` 运行，如何解释工具输出？
- Output:
  `Invalid read of size 4 at 0x109161: main (null.c:5)`
  `Address 0x0 is not stack'd, malloc'd or (recently) free'd`
  `HEAP SUMMARY: 0 allocs, 0 frees, 0 bytes allocated`
- Analysis:
  `valgrind` 检测到 `null.c:5` 试图从非法地址 `0x0` 读取 4 字节（`int`），触发 `SIGSEGV`；由于未调用 `malloc`，堆内存分配与泄漏均为 0。

## Q4: 使用 `malloc()` 分配内存但在退出前忘记释放（`leak.c`），`gdb` 和 `valgrind` 分别有何表现？
- Output:
  - `gdb`: 正常退出（`exited normally`），无任何警告。
  - `valgrind`: `LEAK SUMMARY: definitely lost: 40 bytes in 1 blocks`
- Analysis:
  `gdb` 无法检测未崩溃的内存泄漏；`valgrind` 在程序退出时检查堆记录，精准捕获未释放的 40 字节内存。

## Q5: 用 `malloc` 创建大小为 100 的整数数组 `data`，设置 `data[100] = 0`（`oob.c`），会发生什么？程序是否正确？
- Output:
  - 直接运行：表面正常退出，无崩溃。
  - `valgrind`: `Invalid write of size 4 at main (oob.c:5)`
- Analysis:
  **程序不正确。** 数组有效下标为 `0..99`，写入 `data[100]` 属于越界写入（off-by-one），虽未立即崩溃但会破坏堆元数据，`valgrind` 能直接捕获该错误。

## Q6: 分配整数数组，释放后再尝试打印元素值（`uaf.c`），程序会运行吗？`valgrind` 怎么说？
- Output:
  - 直接运行：正常运行并输出数值（如 `99` 或残留垃圾值）。
  - `valgrind`: `Invalid read of size 4 at main (uaf.c:8) — inside a block of size 40 free'd`
- Analysis:
  属于释放后使用（Use-After-Free）。`free()` 后内存页尚未立刻归还内核，直接运行仍能读出原数据；`valgrind` 将该块标记为已释放并准确报错。

## Q7: 传递一个偏移指针给 `free()`（如 `free(data + 5)`，`badfree.c`），会发生什么？需要工具才能发现吗？
- Output:
  - 直接运行：`free(): invalid pointer` 随后 `Aborted (core dumped)`
  - `valgrind`: `Invalid free() / delete / delete[] / realloc()`
- Analysis:
  **不需要工具即可发现。** glibc 分配器在 `malloc` 返回地址前保存了块头部元数据，传入偏移指针会导致 `free()` 校验元数据失败并直接中止进程。

## Q8: 用 `realloc()` 实现动态向量 `Vector`（`vector.c`），性能与链表相比如何？`valgrind` 结果如何？
- Output:
  `size=10 cap=16 last=90`
  `HEAP SUMMARY: in use at exit: 0 bytes in 0 blocks`
  `ERROR SUMMARY: 0 errors from 0 contexts`
- Analysis:
  - **性能对比：** 倍增扩容的 `Vector` 支持 $O(1)$ 随机访问、内存连续（缓存友好）、均摊插入 $O(1)$，但扩容时需整体拷贝；链表节点分散，随机访问 $O(n)$ 且有指针开销，但已知位置插入/删除为 $O(1)$ 且无扩容抖动。
  - **调试结果：** 经 `valgrind` 验证零泄漏、零内存错误。

## Q9: 阅读 `gdb` 与 `valgrind` 手册，总结两者的定位与核心调试价值
- Analysis:
  - **`gdb`：** 交互式源码调试器，用于定位崩溃现场（`SIGSEGV`、`SIGABRT`）、设置断点单步跟踪控制流及检查调用栈与变量。
  - **`valgrind`：** 动态内存检测工具，用于捕获表面不崩溃但隐蔽的内存缺陷，包括内存泄漏、堆越界读写、释放后使用（Use-After-Free）及非法释放。
