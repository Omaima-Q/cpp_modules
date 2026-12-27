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

</div>

> The last module: three small programs, each built around the container that fits the
> problem. A container used in one exercise can't be used again in the next ones.

<div align="center">

**[📂 Exercises](#-exercises-at-a-glance)** &nbsp;•&nbsp; **[🎓 Evaluation](#-evaluation-questions)** &nbsp;•&nbsp; **[🚀 Compile & Run](#-how-to-compile--run)**

</div>

---

## 📂 Exercises at a Glance

| Exercise | Name | Container | Why this one |
| :--- | :--- | :--- | :--- |
| **ex00** | Bitcoin Exchange | `std::map` | Keeps the dates sorted and finds one quickly |
| **ex01** | RPN | `std::stack` (over `std::list`) | RPN always needs the last two numbers |
| **ex02** | PmergeMe | `std::vector` and `std::deque` | Both have `[i]`, which the algorithm needs |

---

## 🔹 ex00 · Bitcoin Exchange

The database becomes a `std::map<std::string, double>`: date → rate. Dates written as
`YYYY-MM-DD` sort correctly as plain text, so the map is already in time order.

**Finding the closest earlier date** for `2011-01-05`:

```
 map:   2009-01-02    2011-01-03    2011-01-09    2012-01-11
                          ▲             ▲
                          │             └── upper_bound: first date AFTER ours
                          └── one step back: the answer ✅
```

If the date exists exactly, one step back lands on that exact date. If `upper_bound`
returns `begin()`, there is no earlier date, so it's an error.

| Input line | Output |
| :--- | :--- |
| `2011-01-03 \| 3` | `2011-01-03 => 3 = 0.9` |
| `2012-01-11 \| -1` | `Error: not a positive number.` |
| `2001-42-42` | `Error: bad input => 2001-42-42` |
| `2012-01-11 \| 2147483648` | `Error: too large a number.` |

A bad line prints an error and the program continues with the next one.

---

## 🔹 ex01 · Reverse Polish Notation

The operator comes **after** its two numbers: `7 7 * 7 -` means `(7 * 7) - 7`.

- A number → push it.
- An operator → pop two numbers, calculate, push the result.
- At the end, exactly **one** number must be left.

```
 token      7        7        *        7        -
          ┌────┐   ┌────┐   ┌────┐   ┌────┐   ┌────┐
          │    │   │ 7  │   │    │   │ 7  │   │    │
          │ 7  │   │ 7  │   │ 49 │   │ 49 │   │ 42 │ ✅
          └────┘   └────┘   └────┘   └────┘   └────┘
```

The first number popped is the **right** one. It matters for `-` and `/`.

Tokens are separated by spaces, numbers are single digits, and division is integer
division (`1 2 /` gives `0`). Division by zero and `int` overflow are errors.

---

## 🔹 ex02 · PmergeMe

The **Ford-Johnson** algorithm (merge-insertion) sorts with very few **comparisons**.

1. **Pair** the numbers and compare each pair: the bigger is `a`, the smaller is `b`.
2. **Sort the pairs** by their `a`, with the same function (recursion).
3. **Main chain**: `b1`, then all the `a`. `b1 < a1`, so it needs no comparison.
4. **Insert** the other `b` with binary search, in a special order.

With `3 5 9 7 4`:

```
 pairs            (3,5) (7,9)  4 alone
 sorted by a      b1=3 a1=5    b2=7 a2=9    b3=4
 main chain       3 5 9
 insert b3=4      3 4 5 9
 insert b2=7      3 4 5 7 9   ✅
```

### 🧮 Why the order `b3 b2`, `b5 b4`, `b11 … b6`?

A binary search among 3 numbers costs 2 comparisons, and among 7 it costs 3. Searching
among 4 already costs 3, so the best sizes are `2^k - 1`. This order (the
**Jacobsthal numbers** 1, 3, 5, 11, 21…) keeps every search inside such a size:

| Group | Search in at most | Comparisons for each |
| :--- | :---: | :---: |
| `b3 b2` | 3 | 2 |
| `b5 b4` | 7 | 3 |
| `b11 … b6` | 15 | 4 |

### 🧱 Blocks

When two numbers are swapped, everything attached to them has to move too. So the code
works on **blocks** inside the same container: size 1, then 2, 4, 8… A block is compared
using only its **last** number, which is its biggest.

The time covers parsing, filling the container **and** sorting. `0` is refused, because
the subject asks for positive integers.

---

## 🎓 Evaluation Questions

<details>
<summary><b>Why <code>std::map</code> and not <code>std::vector</code> in ex00?</b></summary>
<br/>
The map keeps the dates sorted by itself, and <code>upper_bound</code> finds a date in O(log n).
</details>

<details>
<summary><b>Why <code>std::stack&lt;int, std::list&lt;int&gt; &gt;</code>?</b></summary>
<br/>
<code>std::stack</code> is an adaptor: it needs a container inside, and the default is <code>std::deque</code>. Choosing <code>std::list</code> leaves <code>std::deque</code> free for ex02.
</details>

<details>
<summary><b>Why is <code>std::deque</code> usually slower than <code>std::vector</code> here?</b></summary>
<br/>
A vector is one continuous piece of memory. A deque is several pieces, so each <code>[i]</code> first has to find the right piece.
</details>

<details>
<summary><b>Why write the algorithm twice instead of using a template?</b></summary>
<br/>
The subject strongly advises it: one implementation for each container.
</details>

---

## 🚀 How to Compile & Run

ex00 reads **`data.csv`** from the current folder. It comes with the subject, so copy it into `ex00/` first.

```bash
cd ex00 && make && ./btc input.txt
cd ex01 && make && ./RPN "8 9 * 9 - 9 - 9 - 4 - 1 +"
cd ex02 && make && ./PmergeMe 3 5 9 7 4
./PmergeMe `jot -r 3000 1 100000 | tr '\n' ' '`     # macOS
./PmergeMe `shuf -i 1-100000 -n 3000 | tr "\n" " "`  # Linux
```

---

<div align="center">

<sub><a href="../cpp08/README.md">⬅ cpp08</a> &nbsp;•&nbsp; <a href="../README.md">All modules</a></sub>

</div>
