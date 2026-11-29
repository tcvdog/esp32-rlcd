# 英语语法卡语境核验

## 已修复

| ID | 问题 | 修复 |
|---|---|---|
| 1 | 原句已有 She，空位重复 | 改为 `___ is my sister. She is ten.` |
| 2 | 孤句 I like ___ 多解 | 增加 `very much`，目标明确为代词宾格 |
| 81 | 语境 where 与 here 不一致 | 语境改为 `if she lives here` |
| 83 | 语境是过去时，答案 have 不唯一 | 语境改为 `have just finished` |
| 84 | 语境是过去时，答案 has 不唯一 | 语境改为 `has gone to school` |
| 85 | 过去完成时没有过去参照点 | 改为 `before we arrived` |
| 97 | 工作未完成与 they aren't ready 关系弱 | 语境改为 `They are still working.` |

## 仍需注意

| ID | 问题 | 处理 |
|---|---|---|
| 55 | zero article 与 the school 都可能 | 需要 accepted_answers: `— / the` |
| 90 | will 与 are going to 都可能 | 需要 accepted_answers: `will / are going to` |

## 核验结论

```text
100 题：语法形式全部可读
多数题：微型语境能限定答案
少数题：仍需 accepted_answers 或更精确语境
```

这批题适合作为第一版语法线，不适合宣称“每题唯一标准答案”。

## 语境重复清理

发现 13 条语境与镂空句高度重复，已替换为句外语境：

```text
17 28 35 42 45 48 52 62 70 78 79 80 92
```

原则：语境只能提供时间和场景，不能把带答案的原句再写一遍。
