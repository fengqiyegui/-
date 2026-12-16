# 自习室计费单

姓名：叶宇豪  
学号：202614870326

## 功能

用 C++17 完成，沿用了第四章的 `Time` 和 `StudySession`。

- 每条记录保存编号、姓名、座位类型、开始和结束时间、状态、时长、费用。
- 标准座每 30 分钟 2 元，安静座每 30 分钟 3 元，不足 30 分钟按一段算。
- 新记录是“使用中”，时长和费用都是 0。第一次 `finish` 的结束时间晚于开始时间时结算并返回 `true`；重复 `finish` 或结束时间不晚于开始时间时返回 `false`，状态不变。
- 用数组保存了 3 条记录，姓名用 `string`，中间的空格会保留。
- `findById` 按编号返回元素地址，找不到返回 `nullptr`；找到后通过指针调用 `finish`。
- `countFinished` 统计已结束数量，`totalFee` 计算总费用。
- 拓展选了 A，用 `vector` 保存记录，并 `push_back` 了第 4 条记录。

设计图在 `design.pdf` 里。

## 编译与运行

需要支持 C++17 的 `g++`。直接用 `make` 也可以。

```bash
g++ -std=c++17 main.cpp -o studyroom
./studyroom

# 只跑测试
./studyroom --test

# 拓展 A
g++ -std=c++17 extension_vector.cpp -o extension_vector
./extension_vector
```

## 测试结果摘要

11 项必做测试全部通过，最后输出 `必做测试：11/11 通过`。

演示数据跑出来是：101 号 55 分钟 4 元，202 号 91 分钟 12 元，303 号使用中，汇总已结束 2 条、使用中 1 条、总费用 16 元。

测试 10 里 `backup` 单独结算后是 30 分钟 2 元，原记录 101 是 55 分钟 4 元，`backup` 没有算进数组汇总。测试 11 的姓名 `Chen Ming` 中间空格也还在。

拓展 A 的自检通过，加入 404 号记录后一共 4 条，用指针结算后是 65 分钟 9 元，最后 3 条已结束，总费用 25 元。

## 拓展方向

选的是 A。用 `std::vector<StudySession>` 保存记录，在原来的三条后面加入了第 4 条：404、王同学、安静座、12:40 开始。加完以后先显示和统计，再用 `findById` 找到它，用 `p404->finish(Time(13, 45))` 结算。

`push_back` 可能会让之前的元素地址失效，所以指针是在所有数据都加完之后才取的。

## GitHub

仓库地址：https://github.com/fengqiyegui/-  
本次提交：5b14a7f
