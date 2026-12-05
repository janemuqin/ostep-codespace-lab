# COMP312 Operating Systems — Chapter 7 Analysis (CPU Scheduling)
- **Student:** 순티엔 (SUN TIAN)
- **Student ID:** 23215198

---

## Q1: 长度为 200 的 3 个工作，在 FIFO 和 SJF 下的表现如何？
- Output:
  `data/q1_fifo.txt`, `data/q1_sjf.txt`
- Analysis:
  两者结果完全相同：平均响应时间 `200.00`，平均周转时间 `400.00`。因为 3 个任务长度一致（均为 200），按到达顺序执行（FIFO）与按最短作业优先执行（SJF）的调度序列完全一样。

## Q2: 工作长度为 `100, 200, 300` 时，FIFO 和 SJF 的表现如何？
- Output:
  `data/q2_fifo.txt`, `data/q2_sjf.txt`
- Analysis:
  两者结果依然相同：平均响应时间 `133.33`，平均周转时间 `333.33`。因为输入任务本身已经严格按从短到长（`100 → 200 → 300`）排列，FIFO 的执行顺序与 SJF 完全一致。

## Q3: 工作长度为 `100, 200, 300`，使用 RR 调度策略且时间片 `q = 1` 时表现如何？
- Output:
  `data/q3_rr.txt`
- Analysis:
  平均响应时间大幅降至 `1.00`，但平均周转时间上升至 `465.67`。时间片极短（`q = 1`）使所有任务几乎立刻获得首次响应；但频繁轮转交替导致各个任务都拖到很晚才完成，从而拉高了平均周转时间。

## Q4: 对于什么类型的工作负载，SJF 提供与 FIFO 相同的周转时间？
- Output:
  `data/q1_fifo.txt`, `data/q1_sjf.txt`, `data/q2_fifo.txt`, `data/q2_sjf.txt`
- Analysis:
  当所有任务的长度完全相同，或者任务到达的顺序本身就已经严格按照从短到长排列时，SJF 与 FIFO 的调度顺序完全一致，因此两者的周转时间相同。

## Q5: 对于什么类型的工作负载和量子（时间片）长度，SJF 提供与 RR 相同的响应时间？
- Output:
  `data/q1_sjf.txt`, `data/q7_rr_sweep.txt` (`q=200`)
- Analysis:
  当所有工作长度相同，且 RR 的时间片长度 $q$ 大于或等于工作长度（$q \ge \text{job length}$）时，每个任务都能在各自的首个时间片内一次性运行完毕，不再发生时间片轮转抢占，此时 RR 退化为顺序执行，与 SJF 具有完全相同的响应时间。

## Q6: 随着工作长度的增加，SJF 的响应时间会怎样？
- Output:
  `data/q1_sjf.txt`, `data/q2_sjf.txt`
- Analysis:
  随着工作长度的增加，SJF 的响应时间会**线性增长**。因为 SJF 是非抢占式调度，排在后面的每个任务都必须等待前面所有较短任务完全执行完毕后才能首次获得 CPU。

## Q7: 随着量子（时间片）长度的增加，RR 的响应时间会怎样？给定 $N$ 个工作的最坏情况是什么？
- Output:
  `data/q7_rr_sweep.txt`
- Analysis:
  随着时间片 $q$ 的增大，RR 的平均响应时间会**线性上升**（同时平均周转时间逐渐下降并趋近于 FIFO）。对于同时到达的 $N$ 个工作，最坏情况出现在队列末尾的第 $N$ 个任务，它必须等待前面 $N - 1$ 个任务各自运行完一整个时间片后才能首次响应，其最坏响应时间为 $(N - 1) \cdot q$。
