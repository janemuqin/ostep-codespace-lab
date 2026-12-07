# COMP312 Operating Systems — Chapter 16 Homework (Segmentation: `segmentation.py`)
- **Student:** 순티엔 (SUN TIAN)
- **Student ID:** 23215198

---

## Q1: 使用 `-a 128 -p 512 -b 0 -l 20 -B 512 -L 20` 与种子 `0`、`1`、`2` 转换虚拟地址
- Output:
  - **Seed 0**: `VA 1 (99)` -> `SEGMENTATION VIOLATION (SEG1)`，其余地址均落入 `[20, 108)` 非法区间触发越界。
  - **Seed 1**: `VA 0 (17)` -> `VALID in SEG0: 17`；`VA 1 (108)` -> `VALID in SEG1: 492` (`512 + (108 - 128)`)；其余 (`97, 32, 63`) 均 `SEGMENTATION VIOLATION`。
  - **Seed 2**: `VA 0 (121)` -> `VALID in SEG1: 505` (`512 + (121 - 128)`)；其余均 `SEGMENTATION VIOLATION`。
- Analysis:
  128 字节地址空间中，最高位（第 6 位）区分段号：段 0 正向增长（合法区间 `[0, 20)`），段 1 反向增长（合法区间 `[128 - 20, 128) = [108, 128)`），负向偏移按 $\text{Base}_1 + (\text{VA} - 128)$ 计算。

## Q2: 段 0 中最高的合法虚拟地址？段 1 中最低的合法虚拟地址？整个空间中最低和最高的非法地址？如何用 `-A` 测试？
- Output:
  使用 `-A 19,20,107,108,127` 验证：
  - `VA 0 (19)` -> `VALID in SEG0: 19`（段 0 最高合法地址）
  - `VA 1 (20)` -> `SEGMENTATION VIOLATION (SEG0)`（最低非法地址）
  - `VA 2 (107)` -> `SEGMENTATION VIOLATION (SEG1)`（最高非法地址）
  - `VA 3 (108)` -> `VALID in SEG1: 492`（段 1 最低合法地址）
  - `VA 4 (127)` -> `VALID in SEG1: 511`
- Analysis:
  段 0 正向覆盖 `[0, 20)`，故最高合法地址为 `19`；段 1 反向覆盖 `[108, 128)`，故最低合法地址为 `108`；中间未映射空洞 `[20, 107]` 为非法区间。

## Q3: 128 字节物理内存中的 16 字节地址空间：怎样的基址和界限使 `0..15` 产生“有效、有效、违规、...、违规、有效、有效”？
- Output:
  使用 `-a 16 -p 128 -b 0 -l 2 -B 128 -L 2 -A 0,1,2,13,14,15 -c`：
  - `VA 0 (0)` -> `VALID in SEG0: 0`、`VA 1 (1)` -> `VALID in SEG0: 1`
  - `VA 2 (2)` 至 `VA 13 (13)` -> 均 `SEGMENTATION VIOLATION`
  - `VA 14 (14)` -> `VALID in SEG1: 126`、`VA 15 (15)` -> `VALID in SEG1: 127`
- Analysis:
  段 0 需保留前 2 字节（`-l 2`），段 1 需保留最后 2 字节（`-L 2`），即可让头尾各 2 个虚拟地址合法、中间 `2..13` 全部越界；基址只需保证物理空间不重叠且不越界（如 `-b 0 -B 128`）。

## Q4: 让大约 90% 的随机虚拟地址有效：如何配置？哪些参数重要？
- Output:
  运行 `segmentation.py -a 128 -p 512 -b 0 -l 58 -B 512 -L 58 -n 100 -s 7 -c`，实测 100 个随机虚拟地址中有 `92` 个有效（`92%`）。
- Analysis:
  核心参数为地址空间大小（`-a`）与两个界限寄存器（`-l` 和 `-L`）。有效地址比例取决于两段合法容量之和与总地址空间的比值 $\frac{\text{Limit}_0 + \text{Limit}_1}{\text{asize}}$；在默认 `128` 字节空间下设 `-l 58 -L 58`，理论有效率为 $\frac{58 + 58}{128} = 90.6\%$，与基址大小无关。

## Q5: 能否让所有虚拟地址都无效？怎么做？
- Output:
  运行 `segmentation.py -a 128 -p 512 -b 0 -l 0 -B 512 -L 0 -n 20 -c`，实测 20 个随机虚拟地址全部返回 `SEGMENTATION VIOLATION`，有效地址数量为 `0`（`0%`）。
- Analysis:
  可以。将两个段的界限寄存器均设为 `0`（`-l 0 -L 0`），使得段 0 与段 1 的合法长度均为 `0`，任何虚拟地址的偏移量都会大于等于界限，从而触发段越界异常。
