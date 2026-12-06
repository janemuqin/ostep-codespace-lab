# COMP312 Operating Systems — Chapter 15 Homework (Address Translation: `relocation.py`)
- **Student:** 순티엔 (SUN TIAN)
- **Student ID:** 23215198

---

## Q1: 使用种子 `1`、`2`、`3` 运行 `relocation.py`，判断每个虚拟地址是否在界限内，界限内计算物理地址转换
- Output:
  - **Seed 1** (`Base = 13884`, `Limit = 290`): `VA 1 (261)` -> `VALID: 14145` (`261 + 13884`); 其余 (`782, 507, 460, 667`) 均 `SEGMENTATION VIOLATION`。
  - **Seed 2** (`Base = 15529`, `Limit = 500`): `VA 0 (57)` -> `VALID: 15586`, `VA 1 (86)` -> `VALID: 15615`; 其余 (`855, 753, 685`) 均 `SEGMENTATION VIOLATION`。
  - **Seed 3** (`Base = 8916`, `Limit = 316`): `VA 3 (67)` -> `VALID: 8983`, `VA 4 (13)` -> `VALID: 8929`; 其余 (`378, 618, 640`) 均 `SEGMENTATION VIOLATION`。
- Analysis:
  基址与界限（Base-and-Bounds）硬件每次访存均校验 $\text{VA} < \text{Limit}$：满足条件时计算 $\text{PA} = \text{Base} + \text{VA}$，否则触发段越界异常。

## Q2: 使用 `-s 0 -n 10` 运行，界限寄存器 `-l` 设为多少才能使所有随机虚拟地址都在界限内？
- Output:
  - `-l 929`: `VA 9 (929)` -> `SEGMENTATION VIOLATION`
  - `-l 930`: `VA 0` 至 `VA 9`（最大值 `929`）全部 `VALID`
- Analysis:
  该序列最大虚拟地址为 `929`，由于越界判断条件为严格不等式 $\text{VA} < \text{Limit}$，界限寄存器至少需设为 `930` 才能使全部 10 个地址合法。

## Q3: 使用 `-s 1 -n 10 -l 100` 运行，基址寄存器 `-b` 可设置的最大值是多少，使地址空间仍完全放在物理内存中？
- Output:
  - `-b 16284`: 正常执行，`VA 8 (96)` -> `VALID: 16380`，`VA 9 (29)` -> `VALID: 16313`
  - `-b 16285`: `Error: address space does not fit into physical memory with those base/bounds values. Base + Limit: 16385 Psize: 16384`
- Analysis:
  默认物理内存为 $16\text{ KB} = 16384\text{ bytes}$，在界限 `Limit = 100` 时需满足 $\text{Base} + \text{Limit} \le \text{Psize}$，因此最大合法基址为 $16384 - 100 = 16284$。

## Q4: 使用较大的地址空间 `-a 4k` 和物理内存 `-p 64k` 重复实验
- Output:
  运行 `relocation.py -s 1 -n 5 -a 4k -p 64k -c`，随机生成的虚拟地址范围扩大至 $[0, 4096)$，基址范围为 $[0, 65536)$，仅当 $\text{VA} < \text{Limit}$ 时返回 `VALID: Base + VA`。
- Analysis:
  扩大地址空间与物理内存后，动态重定位机制完全不变，硬件只需按相同的边界校验与加法偏移完成翻译。


## Q5: 作为界限值的函数，随机生成的虚拟地址中有效的占多大比例？（`limit` 从 `0` 到 `1024`）
- Output:
  实测 5 个种子 × 100 个虚拟地址（默认地址空间 $1\text{ KB} = 1024\text{ bytes}$）：
  - `Limit 0`: `0.0%` | `Limit 128`: `12.6%` | `Limit 256`: `25.0%` | `Limit 384`: `36.4%` | `Limit 512`: `47.0%`
  - `Limit 640`: `60.2%` | `Limit 768`: `71.4%` | `Limit 896`: `84.0%` | `Limit 1024`: `100.0%`
- Analysis:
  有效比例随 `Limit` 呈严格线性增长（斜率为 $1/1024$，即 $\text{Fraction Valid} = \text{Limit} / 1024$）。因为模拟器在 $[0, 1024)$ 区间内均匀随机生成虚拟地址，只有满足 $\text{VA} < \text{Limit}$ 的地址才会通过边界检查。
