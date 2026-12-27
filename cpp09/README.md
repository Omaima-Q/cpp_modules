<div align="center">

<sub><a href="../README.md">⬅ Back to all modules</a></sub>

# 🏁 CPP Module 09

### STL

<p>
  <img src="https://img.shields.io/badge/module-09-0b7285?style=for-the-badge" alt="module 09"/>
  <img src="https://img.shields.io/badge/C%2B%2B-98-00599C?style=for-the-badge" alt="C++ 98"/>
  <img src="https://img.shields.io/badge/exercises-3-555555?style=for-the-badge" alt="exercises 3"/>
  <img src="https://img.shields.io/badge/status-complete-2ea44f?style=for-the-badge" alt="status complete"/>
</p>

<p>
  <img src="https://img.shields.io/badge/-std%3A%3Amap-0b7285?style=flat-square" alt="std::map"/> <img src="https://img.shields.io/badge/-std%3A%3Astack-0b7285?style=flat-square" alt="std::stack"/> <img src="https://img.shields.io/badge/-std%3A%3Avector-0b7285?style=flat-square" alt="std::vector"/> <img src="https://img.shields.io/badge/-std%3A%3Adeque-0b7285?style=flat-square" alt="std::deque"/> <img src="https://img.shields.io/badge/-Ford--Johnson-0b7285?style=flat-square" alt="Ford-Johnson"/>
</p>

</div>

> In [cpp08](../cpp08/README.md) we learned what the containers are. Here the question is
> **which one to choose**. Each exercise is a small program with a problem that fits one
> container well: looking up a date, calculating with a pile, and sorting with as few
> comparisons as possible.

<div align="center">

**[📂 Exercises](#-exercises-at-a-glance)** &nbsp;•&nbsp; **[📘 Concepts](#-concepts-explained)** &nbsp;•&nbsp; **[🎓 Evaluation](#-evaluation-questions)** &nbsp;•&nbsp; **[🚀 Compile & Run](#-how-to-compile--run)**

</div>

---

## 📂 Exercises at a Glance

| Exercise | Name | Description | Key Concepts |
| :--- | :--- | :--- | :--- |
| **ex00** | Bitcoin Exchange | Value of some bitcoins on a given date | `std::map`, `upper_bound`, parsing |
| **ex01** | RPN | Calculator for Reverse Polish Notation | `std::stack`, last in first out |
| **ex02** | PmergeMe | Sort with the Ford-Johnson algorithm | `std::vector`, `std::deque`, recursion, binary search |

All three exercises compile with `c++ -Wall -Wextra -Werror -std=c++98`.

---

### 💡 Key Concept: choose the container that fits the problem

A container used in one exercise is **forbidden** in the next ones, so the choice matters:

```mermaid
flowchart TD
    Q{"What does the<br/>program need?"}
    Q -- "find a date quickly" --> M["🗂️ <b>std::map</b><br/>ex00"]
    Q -- "always the last number" --> S["🍽️ <b>std::stack</b><br/>ex01"]
    Q -- "jump to any position" --> V["📏 <b>std::vector</b> and <b>std::deque</b><br/>ex02"]
```

Think of three everyday objects:
- A **map** is a dictionary 📖: always sorted, so you find a word without reading every page.
- A **stack** is a pile of plates 🍽️: you only touch the one on top.
- A **vector** is a row of numbered lockers 🔢: you go straight to locker 57.

---

## 🔹 ex00 · Bitcoin Exchange

We have a **database** of prices, and an **input file** that asks questions:

```
 data.csv (the prices)              input.txt (the questions)
 ┌──────────────────────┐           ┌──────────────────────┐
 │ date,exchange_rate   │           │ date | value         │
 │ 2011-01-03,0.3       │           │ 2011-01-03 | 3       │ ← 3 bitcoins on that
 │ 2011-01-09,0.32      │           │ 2011-01-09 | 1       │   day: how much?
 │ 2012-01-11,7.1       │           │ 2012-01-11 | 1       │
 └──────────────────────┘           └──────────────────────┘

              2011-01-03 => 3 = 0.9        because 3 × 0.3 = 0.9
```

**The whole program:**

```mermaid
flowchart TD
    A["./btc input.txt"] --> B["loadDatabase<br/>data.csv → std::map"]
    B --> C["read one line of input.txt"]
    C --> D{"Is the line valid?"}
    D -- no --> E["print the error ❌"]
    D -- yes --> F["rateAt(date)<br/>find the price"]
    F --> G["print value × rate ✅"]
    E --> H{"More lines?"}
    G --> H
    H -- yes --> C
    H -- no --> I["end"]
```

### 🗂️ The map: date → rate

```cpp
std::map<std::string, double> _rates;
//       ───┬───────  ──┬───
//         key        value
```

```
        key            value
   ┌──────────────┬───────────┐
   │ "2009-01-02" │    0      │   always sorted by key,
   │ "2011-01-03" │    0.3    │   even if we insert
   │ "2011-01-09" │    0.32   │   in another order
   │ "2012-01-11" │    7.1    │
   └──────────────┴───────────┘
      it->first     it->second
```

**Why can the date stay a `std::string`?** Strings are compared letter by letter, from the left. In `YYYY-MM-DD` the most important part comes first, so text order **is** time order:

```
   2011-01-09                      09-01-2011   (day first)
   2011-01-10                      10-01-2010
          ▲                        ▲
          0 < 1  so it's earlier ✅ 0 < 1 says "earlier", but 2011 is after 2010 ❌
```

This only works because every date has exactly 10 characters, which is one more reason to check the format.

### 🔍 `rateAt`: the closest **earlier** date

The subject says: if the date isn't in the database, use the closest **lower** one.

```cpp
std::map<std::string, double>::const_iterator it = _rates.upper_bound(date);

if (it == _rates.begin())
	throw std::runtime_error("no exchange rate available => " + date);
--it;
return it->second;
```

`upper_bound(date)` gives the first key **after** the date. The answer is always **one step back**. There are 4 cases:

```
 Case 1: the date is missing            looking for 2011-01-05

   2009-01-02    2011-01-03    2011-01-09    2012-01-11    end()
                     ▲             ▲
                     └──── --it ───┘ upper_bound           rate = 0.3 ✅


 Case 2: the date exists                looking for 2011-01-09

   2009-01-02    2011-01-03    2011-01-09    2012-01-11    end()
                                   ▲             ▲
                                   └──── --it ───┘         rate = 0.32 ✅


 Case 3: after the last date            looking for 2050-01-01

   2009-01-02    2011-01-03    2011-01-09    2012-01-11    end()
                                                 ▲           ▲
                                                 └── --it ───┘  rate = 7.1 ✅


 Case 4: before the first date          looking for 2008-01-01

   2009-01-02    2011-01-03    2011-01-09    2012-01-11    end()
       ▲
       └── upper_bound == begin(): nothing before it       Error ❌
```

⚠️ Without the check for `begin()`, case 4 would step **outside** the map: undefined behaviour.

### 🛡️ Checking a line

`"2011-01-03 | 1.2"` is cut in two at `" | "`, then each part is checked:

```
   2011-01-03 | 1.2
   ────┬─────   ─┬─
       │         └── parseNumber: optional sign, digits, at most one dot
       │                          then: not negative, not above 1000
       └── isValidDate: 10 characters, '-' at 4 and 7, digits elsewhere
                        month 1 to 12, day exists in that month
```

| Input line | Output | Why |
| :--- | :--- | :--- |
| `2011-01-03 \| 3` | `2011-01-03 => 3 = 0.9` | valid |
| `2024-02-29 \| 1` | a price | 2024 is a leap year ✅ |
| `2023-02-29 \| 1` | `Error: bad input => ...` | 2023 isn't, so that day doesn't exist |
| `2001-42-42` | `Error: bad input => 2001-42-42` | no `" \| "`, and there's no month 42 |
| `2011-01-03 \| abc` | `Error: bad input => ...` | not a number |
| `2012-01-11 \| -1` | `Error: not a positive number.` | negative |
| `2012-01-11 \| 2147483648` | `Error: too large a number.` | above 1000 |

**When is a year a leap year?**

```mermaid
flowchart LR
    A{"divisible<br/>by 400?"} -- yes --> Y["leap ✅<br/>2000"]
    A -- no --> B{"divisible<br/>by 100?"}
    B -- yes --> N["not leap ❌<br/>1900"]
    B -- no --> C{"divisible<br/>by 4?"}
    C -- yes --> Y2["leap ✅<br/>2024"]
    C -- no --> N2["not leap ❌<br/>2023"]
```

### 🧯 One bad line must not stop the program

The `try/catch` is **inside** the loop, so an error only ends the current line:

```
 while (getline)                          Two kinds of errors:
 ┌──────────────────────────────┐
 │ try   { processLine(line); } │ ──────► bad line     → print, next line
 │ catch { print the error }    │
 └──────────────────────────────┘
 the catch in main ─────────────────────► no file, no database → print, stop
```

---

## 🔹 ex01 · Reverse Polish Notation

In normal notation the operator is **between** the numbers. In RPN it comes **after** them, so brackets are never needed:

| Normal | RPN | Result |
| :--- | :--- | :---: |
| `3 + 4` | `3 4 +` | `7` |
| `(3 + 4) * 2` | `3 4 + 2 *` | `14` |
| `3 + (4 * 2)` | `3 4 2 * +` | `11` |

The last two use the same numbers. Only the **place** of the operators changes.

### 🍽️ The two rules

```mermaid
flowchart TD
    A["read the next token"] --> B{"What is it?"}
    B -- "a digit" --> C["push it"]
    B -- "+ - * /" --> D["pop 2 numbers<br/>calculate<br/>push the result"]
    B -- "anything else" --> E["Error ❌"]
    C --> F{"More tokens?"}
    D --> F
    F -- yes --> A
    F -- no --> G{"Exactly 1<br/>number left?"}
    G -- yes --> H["print it ✅"]
    G -- no --> E
```

**`7 7 * 7 -` step by step:**

```
 token      7        7        *        7        -
          ┌────┐   ┌────┐   ┌────┐   ┌────┐   ┌────┐
          │    │   │ 7  │   │    │   │ 7  │   │    │  ← top
          │ 7  │   │ 7  │   │ 49 │   │ 49 │   │ 42 │
          └────┘   └────┘   └────┘   └────┘   └────┘
           push     push     7 * 7    push    49 - 7 ✅
```

**`1 2 * 2 / 2 * 2 4 - +`, a longer one:**

| Token | Action | Stack (top on the right) |
| :---: | :--- | :--- |
| `1` | push | `1` |
| `2` | push | `1 2` |
| `*` | 1 * 2 | `2` |
| `2` | push | `2 2` |
| `/` | 2 / 2 | `1` |
| `2` | push | `1 2` |
| `*` | 1 * 2 | `2` |
| `2` | push | `2 2` |
| `4` | push | `2 2 4` |
| `-` | 2 - 4 | `2 -2` |
| `+` | 2 + -2 | `0` ✅ |

Look at the `-`: it only used the last two numbers. The first `2` waited at the bottom until the `+`. That's exactly what a stack is for.

### ↔️ The first number popped is the RIGHT one

```
   "7 2 -"              pop → right = 2       left - right
        ┌───┐           pop → left  = 7       7 - 2 = 5 ✅
        │ 2 │ ← top
        │ 7 │           the wrong way round:  2 - 7 = -5 ❌
        └───┘
```

For `+` and `*` the order changes nothing, so this mistake stays hidden until you test `-` or `/`.

### ❌ How it can fail

| Expression | Problem | Where it's caught |
| :--- | :--- | :--- |
| `(1 + 1)` | `(1` is not a valid token | `evaluate` |
| `1 +` | the second `pop` finds an empty stack | `popNumber` |
| `1 2` | two numbers are left at the end | `evaluate` |
| `4 0 /` | division by zero | `applyOperator` |
| `9 9 * 9 * ...` | the result doesn't fit in an `int` | `applyOperator` |
| *(empty)* | nothing to print | `popNumber` |

Two choices the subject leaves open: division is **integer** division (`1 2 /` gives `0`), and a number is a **single digit** from 0 to 9.

### 🧱 Why `std::stack<int, std::list<int> >`?

`std::stack` is a wrapper around another container (see [cpp08 ex02](../cpp08/README.md)). By default, that's a `std::deque`:

```
 std::stack<int>                     std::stack<int, std::list<int> >
 ┌──────────────────────┐            ┌──────────────────────┐
 │ push  pop  top       │            │ push  pop  top       │
 │ ┌──────────────────┐ │            │ ┌──────────────────┐ │
 │ │ std::deque<int>  │ │            │ │ std::list<int>   │ │
 │ └──────────────────┘ │            │ └──────────────────┘ │
 └──────────────────────┘            └──────────────────────┘
   deque is used here,                 deque stays free
   and we want it in ex02 🤔           for ex02 ✅
```

⚠️ The space in `> >` is needed: in C++98, `>>` is read as the shift operator.

---

## 🔹 ex02 · PmergeMe

**Ford-Johnson** (or merge-insertion) sorts numbers using very few **comparisons**. The idea comes from two facts:

1. Inserting a number into a sorted list with **binary search** is cheap.
2. It's cheapest when the list has exactly **1, 3, 7, 15…** numbers.

So the whole algorithm is a way to insert everything at the right moment.

### 🗺️ The five steps

```mermaid
flowchart TD
    A["1️⃣ <b>Pair</b><br/>compare two by two<br/>bigger = a, smaller = b"] --> B["2️⃣ <b>Sort the pairs</b> by their a<br/>same function again"]
    B --> C["3️⃣ <b>Main chain</b><br/>b1, then all the a"]
    C --> D["4️⃣ <b>Insert the other b</b><br/>binary search<br/>b3 b2, b5 b4, b11 ... b6"]
    D --> E["5️⃣ <b>Copy</b> in the new order"]
    B -. "recursion" .-> A
```

### 🐣 A small example: `3 5 9 7 4`

**1. Pair.** Two comparisons. In the second pair, 9 and 7 swap:

```
    before     (3  5)   (9  7)   4
    after      (3  5)   (7  9)   4        4 has no partner
                b  a     b  a    b
```

**2. Sort the pairs by `a`.** `5 < 9`, already sorted. One comparison.

```
        a1 = 5       a2 = 9
        │            │
        b1 = 3       b2 = 7       b3 = 4 (alone)
```

**3. Main chain.** We know `b1 < a1 < a2`, so this is sorted **for free**:

```
        ┌───┬───┬───┐
        │ 3 │ 5 │ 9 │         still waiting: b2 = 7, b3 = 4
        └───┴───┴───┘
         b1  a1  a2
```

**4. Insert `b3`, then `b2`**, with 2 comparisons each:

```
   b3 = 4      3   5   9              4 < 5 → left      4 > 3 → right
                   ▲ start in the middle
               3  [4]  5   9

   b2 = 7      3   4   5  │ 9         7 > 4 → right     7 > 5 → right
                   ▲      │
               only here  └── 9 is a2, the partner of b2.
                              We already know 7 < 9: don't compare again!
               3   4   5  [7]  9   ✅
```

Total: 2 + 1 + 2 + 2 = **7 comparisons**, the best possible worst case for 5 numbers.

### 🎯 Why the strange order `b3 b2`, `b5 b4`, `b11 … b6`?

Binary search cuts the list in half each time. Look at the cost of each list size:

```
 numbers in the list    1   2   3   4   5   6   7   8  ...  15   16
 comparisons (max)      1   2   2   3   3   3   3   4  ...   4    5
                        ▲       ▲               ▲            ▲
                        └───────┴───── best ────┴────────────┘
                              1, 3, 7, 15 = 2ᵏ - 1
```

3 numbers cost the same as 2, so searching in 2 is a waste. We want full sizes.

**If we insert `b2` first:**

```
   chain   b1 a1 a2 a3          b2 < a2 → search in  b1 a1            2 numbers → 2 comparisons
   then    b1 .. a1 .. a2 a3    b3 < a3 → search in  b1 b2 a1 a2      4 numbers → 3 comparisons 😕
                                                                      total: 5
```

**If we insert `b3` first:**

```
   chain   b1 a1 a2 a3          b3 < a3 → search in  b1 a1 a2         3 numbers → 2 comparisons
   then    b1 .. a1 .. a2 a3    b2 < a2 → at most    b1 a1 b3         3 numbers → 2 comparisons 😀
                                                                      total: 4
```

The same rule gives the next groups:

| Group | Search in at most | Comparisons for each |
| :--- | :---: | :---: |
| `b3 b2` | 3 | 2 |
| `b5 b4` | 7 | 3 |
| `b11 … b6` | 15 | 4 |
| `b21 … b12` | 31 | 5 |

**Where do 3, 5, 11, 21 come from?** They are the **Jacobsthal numbers**. Each one is the previous + 2 × the one before it:

```
   1      3      5      11      21      43
          └──┬───┘      ▲
             │          │
        5 + 2 × 3 = 11 ─┘          11 + 2 × 5 = 21       21 + 2 × 11 = 43
```

In the code, `current` and `previous` are two neighbours in this list:

```cpp
std::size_t next = current + 2 * previous;   // next Jacobsthal number
searchSize = searchSize * 2 + 1;             // 3, 7, 15, 31...
```

### 🧱 Blocks: how the pairs stay together

When `a` moves, its `b` must follow it. Instead of a structure for pairs, the code keeps each pair **side by side** and moves them as one **block**. A block is represented by its **last** number, its biggest:

```
 blockSize 1     [11] [2] [17] [0] [16] [8] [6] [15] [10] [3] [21]

 blockSize 2     [2 11] [0 17] [8 16] [6 15] [3 10]  21
                     ▲      ▲      ▲      ▲      ▲   └── not a full block: waits
                     └──────┴──────┴──────┴──────┘
                      only these are compared

 blockSize 4     [2 11 0 17] [6 15 8 16]  3 10 21
                          ▲           ▲
```

### 🔬 A full example with 11 numbers

This is what the program really does with `11 2 17 0 16 8 6 15 10 3 21`.

**⬇️ Going down: only steps 1 and 2**

```
 size 1   compare neighbours          11>2  17>0  16>8  6<15  10>3     5 comparisons
          [2][11] [0][17] [8][16] [6][15] [3][10] [21]

 size 2   compare the last numbers    11<17     16>15 swap!            2 comparisons
          [2 11][0 17]   [6 15][8 16]   [3 10]  21

 size 4   compare the last numbers    17>16 swap!                      1 comparison
          [6 15 8 16] [2 11 0 17]  3 10 21

 size 8   only one block: nothing to compare, go back up ⬆️
```

**⬆️ Coming back up: steps 3, 4 and 5**

*Size 4*: one pair, so the chain is `b1 a1` and nothing is left to insert.

*Size 2*: the blocks are

```
          [6 15]  [8 16]  [2 11]  [0 17]  [3 10]   21
            b1      a1      b2      a2      b3     waits

 chain    15 16 17                       (the last number of b1, a1, a2)
 b3 = 10  search in 15 16 17          →  10 15 16 17                   2 comparisons
 b2 = 11  search in 10 15 16          →  10 11 15 16 17                2 comparisons

 copy     [3 10] [2 11] [6 15] [8 16] [0 17]  21
```

Every block moved with its small number inside. Now the `a` are sorted.

*Size 1*: the blocks are

```
          3   10    2   11    6   15    8   16    0   17    21
          b1  a1    b2  a2    b3  a3    b4  a4    b5  a5    b6 (alone)

 chain                          3 10 11 15 16 17
 b3 = 6    in the first 3    →  3 [6] 10 11 15 16 17                   2 comparisons
 b2 = 2    in the first 3    →  [2] 3 6 10 11 15 16 17                 2 comparisons
 b5 = 0    in the first 7    →  [0] 2 3 6 10 11 15 16 17               3 comparisons
 b4 = 8    in the first 7    →  0 2 3 6 [8] 10 11 15 16 17             3 comparisons
 b6 = 21   in all 10         →  0 2 3 6 8 10 11 15 16 17 [21]          3 comparisons
```

Total: 5 + 2 + 1 + 4 + 13 = **25 comparisons**. The most it could ever need for 11 numbers is 26.

```mermaid
flowchart TD
    A["sort, blockSize 1<br/>pair"] --> B["sort, blockSize 2<br/>pair"]
    B --> C["sort, blockSize 4<br/>pair"]
    C --> D["sort, blockSize 8<br/>less than 2 blocks: return"]
    D --> C2["blockSize 4<br/>insert, copy"]
    C2 --> B2["blockSize 2<br/>insert, copy"]
    B2 --> A2["blockSize 1<br/>insert, copy ✅ sorted"]
```

### 🧭 From the drawing to the code

| In the drawing | In the code |
| :--- | :--- |
| a pair | the blocks `i * 2` and `i * 2 + 1` |
| swap two blocks | `std::swap_ranges(left, right, right)` |
| sort the pairs by `a` | `sortVector(numbers, blockSize * 2)` |
| the main chain | `chain`, which stores **where each block starts** |
| the last number of a block | `numbers[start + blockSize - 1]` |
| where `b3` starts | `(b - 1) * 2 * blockSize` |
| "in the first 3" | `high = std::min(searchSize, chain.size())` |

Why store positions in `chain` and not the numbers? Moving one position is cheap, while moving a whole block isn't. The blocks move only once, at step 5.

### ⏱️ The time

```
   start ──► read the arguments ──► fill the container ──► sort ──► stop
             └───────────────── all of this is counted ─────────┘
```

```bash
$ ./PmergeMe 3 5 9 7 4
Before: 3 5 9 7 4
After: 3 4 5 7 9
Time to process a range of 5 elements with std::vector : 11.901 us
Time to process a range of 5 elements with std::deque : 10.183 us
```

The times change from run to run. Use 3000 numbers to see a clear difference: in one test, the vector took 1908 us and the deque 5023 us.

---

## 📘 Concepts explained

### 1. How does a `std::map` find a key so fast?
It's usually stored as a **tree**. Smaller keys go left, bigger keys go right:

```
                       2011-01-09
                      ╱          ╲
             2009-01-02          2012-01-11
                       ╲
                        2011-01-03

   looking for 2011-01-03:   smaller than 2011-01-09 → left
                             bigger than 2009-01-02  → right
                             found ✅  (3 steps)
```

Each step drops a big part of the tree. With 1,000 dates it takes about 10 steps, not 1,000.

### 2. `find`, `lower_bound` and `upper_bound`

With the keys `10 20 30`:

| Call | Meaning | Looking for `20` | Looking for `25` |
| :--- | :--- | :---: | :---: |
| `find(k)` | exactly `k` | `20` | `end()` |
| `lower_bound(k)` | first key **≥** `k` | `20` | `30` |
| `upper_bound(k)` | first key **>** `k` | `30` | `30` |

With `upper_bound`, "one step back" is right in both cases. With `lower_bound`, we would need an extra test for an exact match.

### 3. `map[key]` can create an element
```cpp
std::map<std::string, double> rates;
std::cout << rates["2050-01-01"];     // prints 0...
std::cout << rates.size();            // ...and prints 1: the key now exists ⚠️
```
`[]` is good for **writing**, as in `loadDatabase`. For **reading**, use `find` or `upper_bound`. That's also why `[]` doesn't compile in a `const` function.

### 4. Binary search
Guess a number between 1 and 100: you say 50 first, not 1. Each answer removes half:

```
   looking for the place of 8 in    0  2  3  6  10  11  15

   low                 high         middle = 6      8 > 6  → go right
    0  2  3 [6] 10 11 15

                low    high         middle = 11     8 < 11 → go left
                10 [11] 15

                [10]                middle = 10     8 < 10 → go left

    0  2  3  6  ▲  10  11  15       insert here: 3 comparisons for 7 numbers ✅
```

It only works on a **sorted** list. That's why the main chain must stay sorted all the time.

### 5. Recursion
`sortVector` calls itself with bigger blocks. Every recursion needs two things:

| | In our code |
| :--- | :--- |
| A **stop** condition | `if (pairs == 0) return;` |
| A step **closer** to it | `blockSize * 2`, so there are half as many blocks |

### 6. Why does `vector` usually beat `deque` here?

```
 vector    ┌───┬───┬───┬───┬───┬───┐
           │   │   │   │   │   │   │      v[4] = start + 4, one step
           └───┴───┴───┴───┴───┴───┘

 deque     ┌─────┐    ┌───┬───┬───┐
           │  ●──┼──► │   │   │   │       d[4] = which piece? then where in it?
           │  ●──┼─┐  └───┴───┴───┘       two steps
           └─────┘ │  ┌───┬───┬───┐
                   └► │   │   │   │
                      └───┴───┴───┘
```

The sorting uses `[i]` all the time, so this small difference adds up.

### 7. Why count comparisons?
For a computer, comparing two `int`s is very cheap, and `std::sort` is faster in practice. Ford-Johnson matters when **one comparison is expensive**, for example a tennis match between two players 🎾.

| Numbers | Ford-Johnson, worst case |
| :---: | :---: |
| 5 | 7 |
| 11 | 26 |
| 21 | 66 |

For these three sizes, no algorithm that compares numbers can have a better worst case.

### 8. Checking for overflow in time
```
   int  × int   → the overflow has already happened, too late to check ❌
   long × long  → the true result, compare it with INT_MAX, then convert ✅
```
`RPN` calculates in `long`, and `PmergeMe` reads its arguments into a `long`. It works because a `long` has 64 bits on our machines.

---

## 🎓 Evaluation questions

Try to answer before you open them 👇

<details>
<summary><b>Why <code>std::map</code> in ex00 and not <code>std::vector</code>?</b></summary>
<br/>

The map stays sorted by itself and finds a date in a few steps. With a vector, we would have to sort it and write the search ourselves.
</details>

<details>
<summary><b>What happens if the date is before the first one in the database?</b></summary>
<br/>

`upper_bound` returns `begin()`. There's no earlier date, so the program prints an error for that line and continues.
</details>

<details>
<summary><b>Why use <code>upper_bound</code> and not <code>find</code>?</b></summary>
<br/>

`find` only gives exact matches. `upper_bound`, then one step back, gives the exact date **or** the closest earlier one.
</details>

<details>
<summary><b>Why is a stack the right container for RPN?</b></summary>
<br/>

An operator always uses the last two numbers, and a stack gives back the last thing you put in it.
</details>

<details>
<summary><b>In <code>8 2 /</code>, which number is popped first?</b></summary>
<br/>

`2`, the right one. The calculation is `8 / 2`, so the second number popped goes on the left.
</details>

<details>
<summary><b>Did you use <code>std::deque</code> twice, in the stack and in ex02?</b></summary>
<br/>

No. `std::stack` uses a `std::deque` by default, but here it's told to use a `std::list`.
</details>

<details>
<summary><b>What are <code>a</code> and <code>b</code> in Ford-Johnson?</b></summary>
<br/>

In each pair, `a` is the bigger and `b` is the smaller. The `a` build the main chain, and the `b` are inserted into it.
</details>

<details>
<summary><b>Why is <code>b1</code> never compared?</b></summary>
<br/>

`b1 < a1`, and `a1` is the smallest of all the `a`. So `b1` goes first for free.
</details>

<details>
<summary><b>Why insert <code>b3</code> before <code>b2</code>?</b></summary>
<br/>

Both then search in at most 3 numbers, which costs 2 comparisons each. With `b2` first, `b3` would have to search in 4 numbers, which costs 3.
</details>

<details>
<summary><b>What if there's an odd number of elements?</b></summary>
<br/>

The last one has no `a`. It's treated as the last `b`, and searches in the whole chain because no partner limits it.
</details>

<details>
<summary><b>How are duplicate values handled?</b></summary>
<br/>

Normally. If two numbers are equal, the binary search goes right, so the new one is placed after the other.
</details>

<details>
<summary><b>Why write the algorithm twice instead of using a template?</b></summary>
<br/>

The subject strongly advises it: one implementation for each container, without a generic function.
</details>

<details>
<summary><b>Why is <code>./PmergeMe 0</code> an error?</b></summary>
<br/>

The subject asks for positive integers, and `0` is not positive. `-1`, `abc` and numbers above `INT_MAX` are errors too.
</details>

---

## 🚀 How to Compile & Run

Each exercise has its own **Makefile** (`all`, `clean`, `fclean`, `re`).

⚠️ ex00 reads **`data.csv`** from the current folder. It comes with the subject: copy it into `ex00/` first.

```bash
cd cpp09/ex00 && make && ./btc input.txt
cd cpp09/ex01 && make && ./RPN "8 9 * 9 - 9 - 9 - 4 - 1 +"
cd cpp09/ex02 && make && ./PmergeMe 3 5 9 7 4
```

Test `PmergeMe` with 3000 numbers:
```bash
./PmergeMe `jot -r 3000 1 100000 | tr '\n' ' '`      # macOS
./PmergeMe `shuf -i 1-100000 -n 3000 | tr "\n" " "`  # Linux
```

Check for leaks on macOS:
```bash
leaks --atExit -- ./PmergeMe 3 5 9 7 4
```

---

<div align="center">

<table>
  <tr>
    <td align="left" width="33%"><a href="../cpp08/README.md">⬅ cpp08</a></td>
    <td align="center" width="33%"><a href="../README.md">🏠 All modules</a></td>
    <td align="right" width="33%">&nbsp;</td>
  </tr>
</table>

<sub>Made with ☕ at <b>42 Abu Dhabi</b></sub>

</div>
