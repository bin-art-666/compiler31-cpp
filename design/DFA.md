# 文法 3-1 的词法最小 DFA

![最小 DFA 图](DFA.svg)

初态 q0，死状态 qd。最长匹配识别 id 后查询关键字表。

| 状态 | 接受类别 | 字母 | 数字 | 空白 | + | - | * | / | ( | ) | ∨ | ∧ | ¬ | ; | < 或 > | = | ! | : | 其他 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| qd |  | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd |
| q0 |  | q1 | q2 | q3 | q4 | q5 | q6 | q7 | q8 | q9 | q10 | q11 | q12 | q13 | q14 | q16 | q16 | q17 | qd |
| q1 | id | q1 | q1 | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd |
| q2 | num | qd | q2 | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd |
| q3 | 空白 | qd | qd | q3 | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd |
| q4 | + | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd |
| q5 | - | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd |
| q6 | * | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd |
| q7 | / | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd |
| q8 | ( | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd |
| q9 | ) | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd |
| q10 | ∨ | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd |
| q11 | ∧ | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd |
| q12 | ¬ | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd |
| q13 | ; | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd |
| q14 | rop | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | q15 | qd | qd | qd |
| q15 | rop | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd |
| q16 |  | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | q15 | qd | qd | qd |
| q17 |  | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | q18 | qd | qd | qd |
| q18 | := | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd | qd |

## 最小性

不同输出类别可立即区分。q14 与 q15 可由后缀 = 区分。非接受状态 q0 可接字母得到 id，q16、q17 接等号分别输出 rop、:=，qd 永不接受。20 个状态均可达且两两可区分。
