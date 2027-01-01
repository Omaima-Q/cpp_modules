<div align="center">

<sub><a href="../README.md">⬅ Back to all modules</a></sub>

# 📦 CPP Module 08

### Templated containers, iterators, algorithms

<p>
  <img src="https://img.shields.io/badge/module-08-e8590c?style=for-the-badge" alt="module 08"/>
  <img src="https://img.shields.io/badge/C%2B%2B-98-00599C?style=for-the-badge" alt="C++ 98"/>
  <img src="https://img.shields.io/badge/exercises-3-555555?style=for-the-badge" alt="exercises 3"/>
  <img src="https://img.shields.io/badge/status-complete-2ea44f?style=for-the-badge" alt="status complete"/>
</p>

<p>
  <img src="https://img.shields.io/badge/-containers-e8590c?style=flat-square" alt="containers"/> <img src="https://img.shields.io/badge/-iterators-e8590c?style=flat-square" alt="iterators"/> <img src="https://img.shields.io/badge/-algorithms-e8590c?style=flat-square" alt="algorithms"/> <img src="https://img.shields.io/badge/-std%3A%3Astack-e8590c?style=flat-square" alt="std::stack"/>
</p>

</div>

> This module covers the **STL**, the ready-made toolbox of C++. Until now we built
> everything by hand. Here the goal is the opposite: **use what already exists**.
> It starts with one search function, moves on to a class that measures distances,
> and ends by adding a missing feature to `std::stack`.

<div align="center">

**[📂 Exercises](#-exercises-at-a-glance)** &nbsp;•&nbsp; **[📖 Words](#-words-to-know)** &nbsp;•&nbsp; **[📘 Concepts](#-concepts-explained)** &nbsp;•&nbsp; **[🎓 Evaluation](#-evaluation-questions)** &nbsp;•&nbsp; **[🚀 Compile & Run](#-how-to-compile--run)**

</div>

---

## 📂 Exercises at a Glance

| Exercise | Name | Description | Key Concepts |
| :--- | :--- | :--- | :--- |
| **ex00** | Easy find | Find the first occurrence of a number in any container of ints | `std::find`, `T::iterator`, `typename` |
| **ex01** | Span | Store up to N numbers, find the shortest and longest distance | `std::vector`, `std::sort`, ranges |
| **ex02** | Mutated abomination | A `std::stack` you can loop over | Inheritance, container adaptor, `protected` member `c` |

All three exercises compile with `c++ -Wall -Wextra -Werror -std=c++98`.

---

### 📦 What is a container?

A **container** is an object that **stores a group of other objects** and manages their memory for you: no `new[]`, no `delete[]`, and it grows when you add elements.

Every STL container is a **class template**, so you choose the type of the elements between `< >`:

```cpp
std::vector<int> numbers;        // a container of ints
std::list<std::string> names;    // a container of strings

numbers.push_back(42);           // it grows by itself
numbers.size();                  // it knows how many elements it has
```

| Family | Containers (C++98) | In one sentence |
| :--- | :--- | :--- |
| **Sequence** | `vector`, `list`, `deque` | You decide the order of the elements |
| **Associative** | `set`, `map`, `multiset`, `multimap` | Always sorted by key |
| **Adaptors** | `stack`, `queue`, `priority_queue` | A wrapper around another container, without iterators |

The first two families give you `begin()` and `end()`. `easyfind` uses them to search, and the subject only asks it to handle the **sequence** containers. To choose between them, see [Which container is which?](#1-which-container-is-which)

---

### 📖 Words to know

| Word | Meaning | Seen in |
| :--- | :--- | :---: |
| **STL** | *Standard Template Library*: the ready-made containers, iterators and algorithms of C++ | all |
| **Template** | A model of a function or a class. The compiler fills in the type (see [cpp07](../cpp07/README.md)) | all |
| **Element** | One object stored in a container | all |
| **Iterator** | An object that points to one element and can move to the next | all |
| **Algorithm** | A ready-made function that works on a range, such as `std::find` or `std::sort` | all |
| **Range** | The elements from `first` up to `last`, without `last` itself: `[first, last)` | all |
| **Reference** (`&`) | Another name for an existing object, not a copy | ex00 |
| **Exception** | An error sent with `throw` and received with `catch` (see [cpp05](../cpp05/README.md)) | ex00, ex01 |
| **`typename`** | Tells the compiler "what follows is a type" | ex00, ex02 |
| **Span** | The distance between two numbers: bigger − smaller | ex01 |
| **Overflow** | A result too big for its type, such as a distance that doesn't fit in an `int` | ex01 |
| **Stack** | A pile where the last element in is the first one out (**LIFO**: *Last In, First Out*) | ex02 |
| **Container adaptor** | A class that wraps a container and shows only a few of its functions | ex02 |
| **Inheritance** | A class that receives the members of another class | ex02 |
| **`protected`** | Hidden from the outside, but visible to the classes that inherit | ex02 |
| **`typedef`** | Gives a short name to a long type | ex02 |
| **Undefined behaviour** | Code with no guaranteed result: it may crash, or seem to work | ex02 |

---

### 💡 Key Concept: containers, iterators and algorithms

The STL has three parts, and the **iterator** is the bridge between the other two:

```mermaid
flowchart LR
    C["📦 <b>Containers</b><br/>store the data<br/>vector, list, deque"]
    I["👉 <b>Iterators</b><br/>point at one element<br/>begin, end, ++it, *it"]
    A["⚙️ <b>Algorithms</b><br/>do the work<br/>find, sort, min_element"]
    C -- "give" --> I
    I -- "are used by" --> A
```

Think of a **library** 📚:
- The **container** is the shelf that holds the books.
- The **iterator** is your finger, pointing at one book and moving to the next.
- The **algorithm** is the librarian who says "give me the start and the end of the shelf, and I'll find your book".

The librarian doesn't care what kind of shelf it is. That's why **one** `std::find` works on a `vector`, a `list` and a `deque`.

---

## 🔹 ex00 · Easy find

```cpp
template <typename T>
typename T::iterator easyfind(T &container, int value)
{
	typename T::iterator it = std::find(container.begin(), container.end(), value);

	if (it == container.end())
		throw std::runtime_error("easyfind: value not found");
	return it;
}
```

**🎬 Watch it search:** first for `10`, then for `99`.

<div align="center">
  <img src="images/easyfind.svg" width="760" alt="Animation: looking for 10, the iterator stops at index 1. Looking for 99, it reaches end() and easyfind throws an exception."/>
</div>

**Searching for `10`, step by step:**

```
              ┌────┬────┬────┬────┬────┐
              │ 5  │ 10 │ 20 │ 10 │ 42 │
              └────┴────┴────┴────┴────┘
 step 1         ▲                          5 == 10 ?  no, go on
 step 2              ▲                    10 == 10 ?  yes, stop here ✅
                               ▲
                               └── never reached: we want the FIRST one
```

**Searching for `99`:**

```
              ┌────┬────┬────┬────┬────┐
              │ 5  │ 10 │ 20 │ 10 │ 42 │  end()
              └────┴────┴────┴────┴────┘
                ▲    ▲    ▲    ▲    ▲      ▲
                no   no   no   no   no     └── nothing left: throw ❌
```

**How it works**
- `T` is the **whole container**, such as `std::vector<int>`, not the type of its elements.
- `std::find` does the search. We only decide what to do with the answer.
- It returns an **iterator**, not a copy of the number, so the caller can also modify the element: `*easyfind(vec, 42) = 100;`
- `T &` is a **reference**. With a copy, the iterator would point into something that is destroyed when the function ends.

```bash
$ ./easyfind
vector, looking for 42: found 42 at index 4
vector, looking for 10: found 10 at index 1
vector, looking for 99: easyfind: value not found
list, looking for 20: found 20 at index 2
deque, looking for 5: found 5 at index 0
empty vector, looking for 1: easyfind: value not found
last element is now 100
```

---

## 🔹 ex01 · Span

A **span** is the distance between two numbers. `Span` stores at most `N` integers and finds the shortest and the longest one.

```mermaid
classDiagram
    class Span {
        -unsigned int _maxSize
        -vector~int~ _numbers
        +Span()
        +Span(unsigned int n)
        +Span(const Span &other)
        +operator=(const Span &other)
        +~Span()
        +addNumber(int number)
        +addNumbers(Iterator first, Iterator last)
        +shortestSpan() unsigned int
        +longestSpan() unsigned int
    }
```

| Member | What it does |
| :--- | :--- |
| `addNumber` | Adds one number, throws if the `Span` is full |
| `addNumbers` | Adds a whole range at once, or throws and adds nothing |
| `longestSpan` | Biggest number − smallest number |
| `shortestSpan` | Sorts a copy, then compares the neighbours |

Both span functions throw if there are fewer than 2 numbers, because a distance needs two points.

### 📏 `longestSpan`: only two numbers matter

With `6 3 17 9 11`:

<div align="center">
  <img src="images/longest-span.svg" width="760" alt="Animation: min_element finds 3, max_element finds 17, and the longest span is 17 - 3 = 14."/>
</div>

The same numbers on a line:

```
   0     3        6        9     11                17
   ├─────●────────●────────●─────●─────────────────●──►
         ▲                                         ▲
    min_element                               max_element
         └──────────────── 17 - 3 = 14 ────────────┘
```

The numbers in the middle can't change the answer, so there's **no need to sort**.

### 🔍 `shortestSpan`: sort first, then compare the neighbours

The two **closest** numbers could be anywhere, so we put them side by side:

<div align="center">
  <img src="images/shortest-span.svg" width="760" alt="Animation: a copy of the numbers is sorted into 3, 6, 9, 11, 17, then the neighbours are compared. The shortest span is 11 - 9 = 2."/>
</div>

```
 stored            6     3     17    9     11

 sorted copy       3     6     9     11    17
                    └─┬─┘ └─┬─┘ └─┬─┘ └─┬─┘
 distance             3     3     2     6
                                  ▲
                                  └── shortest span = 2 ✅
```

⚠️ It's not the distance between the two **lowest** numbers. Here those are `3` and `6`, with a distance of `3`, but the answer is `2`, between `9` and `11`.

**Why not compare every pair?** With 10,000 numbers:

| Method | Work |
| :--- | :--- |
| Every pair | about 50,000,000 comparisons 🐢 |
| Sort, then neighbours | roughly 140,000 steps ⚡ |

We sort a **copy**, because the function is `const` and must not reorder the stored numbers.

### 📥 `addNumbers`: a whole range in one call

```cpp
template <typename Iterator>
void addNumbers(Iterator first, Iterator last)
{
	std::size_t count = std::distance(first, last);

	if (count > _maxSize - _numbers.size())
		throw std::runtime_error("Span: not enough space for this range");
	_numbers.insert(_numbers.end(), first, last);
}
```

```mermaid
flowchart TD
    A["sp.addNumbers(first, last)"] --> B["std::distance<br/>how many are coming?"]
    B --> C{"Enough<br/>free places?"}
    C -- yes --> D["insert them all at the end ✅"]
    C -- no --> E["throw, nothing is added ❌"]
```

It's a **template**, so the range can come from a `vector`, a `list` or even a plain array:

```cpp
int array[] = {100, -50, 7};
sp.addNumbers(array, array + 3);              // pointers work as iterators
sp.addNumbers(lst.begin(), lst.end());        // so does a list
```

```bash
$ ./ex01
--- subject test ---
2
14
--- exceptions ---
empty: Span: need at least 2 numbers
one number: Span: need at least 2 numbers
third number in Span(2): Span: already full
--- ranges ---
shortest: 57, longest: 150
range too big: Span: not enough space for this range
--- 100000 numbers ---
...
```

The big test uses random numbers, so its result changes from run to run. The shortest span is usually `0`, because two of the 100,000 numbers are often equal.

---

## 🔹 ex02 · Mutated abomination

A `std::stack` is a pile of plates 🍽️: you add on top, you take from the top, and you only see the top.

```
   push(5)      push(3)      push(737)      pop()

                             ┌───────┐
                             │  737  │ ← top()
                ┌───────┐    ├───────┤    ┌───────┐
                │   3   │    │   3   │    │   3   │ ← top()
   ┌───────┐    ├───────┤    ├───────┤    ├───────┤
   │   5   │    │   5   │    │   5   │    │   5   │
   └───────┘    └───────┘    └───────┘    └───────┘
```

There's no `begin()` and no `end()`, so you can't loop over it. `MutantStack` adds them.

**🎬 Watch it work**, with the numbers of the subject's test:

<div align="center">
  <img src="images/mutantstack.svg" width="760" alt="Animation: numbers are pushed and popped at the top of the stack, then an iterator goes from the bottom to the top and prints 5, 3, 5, 737, 0."/>
</div>

### 🕵️ The secret: a stack is only a wrapper

`std::stack` stores nothing by itself. It hides a normal container inside, a `std::deque` by default, in a member called **`c`**:

```
 MutantStack<int>
 ┌───────────────────────────────────────────┐
 │  begin()   end()                          │ ← what we add
 │                                           │
 │  std::stack<int>                          │
 │  ┌─────────────────────────────────────┐  │
 │  │  push()  pop()  top()  size()       │  │ ← what we inherit
 │  │                                     │  │
 │  │  protected: c = std::deque<int>     │  │
 │  │  ┌─────┬─────┬─────┬─────┐          │  │
 │  │  │  5  │  3  │  5  │ 737 │          │  │ ← already has iterators!
 │  │  └─────┴─────┴─────┴─────┘          │  │
 │  │     ▲                        ▲      │  │
 │  │  c.begin()                c.end()   │  │
 │  └─────────────────────────────────────┘  │
 └───────────────────────────────────────────┘
```

`c` is **`protected`**: hidden from `main`, but visible to a class that inherits. So we don't create iterators, we just **open the door** to the ones that exist.

```cpp
template <typename T>
class MutantStack : public std::stack<T>
{
public:
	typedef typename std::stack<T>::container_type::iterator iterator;

	iterator begin() { return this->c.begin(); }
	iterator end() { return this->c.end(); }
	// + canonical form and const versions
};
```

**Reading the `typedef` from left to right:**

```
 typedef typename  std::stack<T>  ::  container_type  ::  iterator     iterator;
         ───┬────  ──────┬──────      ───────┬──────      ───┬────     ───┬────
            │            │                   │               │            │
      "it's a type"  the parent     its hidden container     │       our short name
                                    (std::deque<T>)          │
                                                  that container's iterator
```

That's what makes `MutantStack<int>::iterator` possible in `main`.

**The proof:** the subject's test prints the same numbers with `MutantStack` and with `std::list`.

```bash
$ ./ex02
--- subject test: MutantStack ---
17
1
5
3
5
737
0
std::stack copy has size 5
--- subject test: std::list ---
17
1
5
3
5
737
0
std::list copy has size 5
--- algorithms ---
30 10 20
10 20 30
...
```

The `algorithms` part is a bonus of having iterators: `std::sort(stack.begin(), stack.end())` now works on a stack!

---

## 📘 Concepts explained

### 1. Which container is which?

**Sequence containers** keep the elements in the order you put them:

```
 vector    ┌───┬───┬───┬───┐
           │ 1 │ 2 │ 3 │ 4 │            one block, grows at the end
           └───┴───┴───┴───┘

 list      ┌───┐    ┌───┐    ┌───┐
           │ 1 │◄──►│ 2 │◄──►│ 3 │      separate nodes, linked both ways
           └───┘    └───┘    └───┘

 deque     ┌───┬───┐  ┌───┬───┐
       ◄── │ 1 │ 2 │  │ 3 │ 4 │ ──►     several blocks, grows at both ends
           └───┴───┘  └───┴───┘
```

| | `vector` | `list` | `deque` |
| :--- | :---: | :---: | :---: |
| `v[2]` | ✅ | ❌ | ✅ |
| Fast add at the end | ✅ | ✅ | ✅ |
| Fast add at the start | ❌ | ✅ | ✅ |
| Fast insert in the middle | ❌ | ✅ | ❌ |
| Works with `std::sort` | ✅ | ❌ (use `lst.sort()`) | ✅ |

**Associative containers** sort the elements by **key**: `std::set` holds keys, and `std::map` holds key → value pairs, like a phone book.

**Container adaptors** wrap another container and show only a few functions: `std::stack`, `std::queue` and `std::priority_queue`. They have **no iterators**, which is the reason for ex02.

### 2. What is an iterator?
An object that behaves like a **pointer** to an element:

| Code | Meaning |
| :--- | :--- |
| `*it` | the element |
| `it->size()` | call a member function of the element |
| `++it` / `--it` | next / previous element |
| `it == ite` | are they at the same place? |

```cpp
for (std::list<int>::iterator it = lst.begin(); it != lst.end(); ++it)
	std::cout << *it << std::endl;
```

A `list` has no `lst[2]`, but this loop works the same way for all three containers.

### 3. `end()` is not the last element
It's the place **just after** it:

```
           ┌────┬────┬────┐
           │ 10 │ 20 │ 30 │  ✖
           └────┴────┴────┘
             ▲         ▲    ▲
          begin()    last  end()     never write *end()
```

- The loop stops when `it == end()`, after the last element has been visited.
- In an **empty** container, `begin() == end()`, so the loop never starts.
- Algorithms return `end()` to say **"not found"**.

### 4. `iterator` vs. `const_iterator`
| | Read `*it` | Write `*it = 5` | Works on a `const` container |
| :--- | :---: | :---: | :---: |
| `iterator` | ✅ | ✅ | ❌ |
| `const_iterator` | ✅ | ❌ | ✅ |

That's why `MutantStack` has two versions of `begin()` and `end()`.

### 5. Why `typename` before `T::iterator`?
The compiler reads the template **before** it knows `T`, so it can't tell what `T::iterator` is:

```mermaid
flowchart LR
    A["T::iterator"] --> B{"Is typename<br/>written before it?"}
    B -- yes --> C["It's a type ✅"]
    B -- no --> D["Taken for a value<br/>❌ compile error"]
```

Outside a template there's no doubt, so `std::vector<int>::iterator it;` doesn't need it.

### 6. The algorithms used here
All of them take a range `[first, last)`: `first` is included, `last` is not.

| Algorithm | Returns | Used in |
| :--- | :--- | :--- |
| `std::find(first, last, value)` | iterator to the first match, or `last` | ex00 |
| `std::min_element(first, last)` | iterator to the smallest element | ex01 |
| `std::max_element(first, last)` | iterator to the biggest element | ex01 |
| `std::sort(first, last)` | nothing, it reorders the range | ex01, ex02 tests |
| `std::distance(first, last)` | how many steps from `first` to `last` | ex00 tests, ex01 |

⚠️ `min_element` and `max_element` return an **iterator**, so you need a `*` to get the number: `*std::min_element(...)`.

`std::find`, `min_element`, `max_element` and `sort` are in `<algorithm>`. `std::distance` is in `<iterator>`.

### 7. Why does `Span` return `unsigned int`?
A distance is never negative, and the biggest one doesn't fit in an `int`:

```
 INT_MIN                          0                          INT_MAX
 -2147483648                                              2147483647
    ├─────────────────────────────┼─────────────────────────────┤
    └──────────────── distance = 4294967295 ────────────────────┘

    int           holds up to   2147483647   ❌ overflow
    unsigned int  holds up to   4294967295   ✅ fits exactly
```

`distanceBetween` converts both numbers to `unsigned int` **before** subtracting. After would be too late, because the overflow would have already happened.

### 8. Why `this->c` and not `c`?
The parent, `std::stack<T>`, depends on `T`. When the compiler reads the template, it doesn't look inside that parent for a plain `c`, and says it doesn't exist. `this->` tells it: "it's a member, check again when you know `T`".

### 9. An iterator can expire
Changing a container can make its old iterators **invalid**:

```cpp
MutantStack<int>::iterator it = mstack.begin();
mstack.push(42);                 // the container changed
std::cout << *it;                // ❌ undefined behaviour
it = mstack.begin();             // ✅ ask for a new one
```

---

## 🎓 Evaluation questions

Try to answer before you open them 👇

<details>
<summary><b>Why use <code>std::find</code> instead of writing a loop?</b></summary>
<br/>

The goal of the module is to use the STL, and the subject says the grade will be bad without it, even if the code works. It's also shorter and already tested.
</details>

<details>
<summary><b>Why doesn't <code>easyfind</code> need to handle <code>std::map</code>?</b></summary>
<br/>

The subject says associative containers aren't required. An element of a `map` is a `std::pair` (key and value), which can't be compared with an `int`.
</details>

<details>
<summary><b>Does <code>easyfind</code> work on a <code>const std::vector&lt;int&gt;</code>?</b></summary>
<br/>

No. A `const` container gives a `const_iterator`, and the function returns an `iterator`. It would need a second version that takes `const T &` and returns `typename T::const_iterator`.
</details>

<details>
<summary><b>Why does <code>shortestSpan</code> sort, but not <code>longestSpan</code>?</b></summary>
<br/>

The longest span only needs the smallest and the biggest number. The shortest could be between any two numbers, and sorting puts the closest ones side by side.
</details>

<details>
<summary><b>What is the shortest span if a number appears twice?</b></summary>
<br/>

`0`: the distance between two equal numbers.
</details>

<details>
<summary><b>Why is <code>addNumbers</code> in the header, when the rest is in <code>Span.cpp</code>?</b></summary>
<br/>

It's a function template, so the compiler must see its whole body (see [cpp07](../cpp07/README.md)). Normal functions aren't allowed in headers.
</details>

<details>
<summary><b>What if <code>c</code> were <code>private</code> in <code>std::stack</code>?</b></summary>
<br/>

`MutantStack` wouldn't compile. A child class can use the `protected` members of its parent, but not the `private` ones.
</details>

<details>
<summary><b>In what order does a <code>MutantStack</code> print?</b></summary>
<br/>

From the bottom to the top: `begin()` is the first element pushed, and `top()` is the last one.
</details>

<details>
<summary><b>Why does <code>std::stack&lt;int&gt; s(mstack);</code> work?</b></summary>
<br/>

With public inheritance, a `MutantStack` **is a** `std::stack`, so it can be copied into one. The copy is a normal stack, without iterators.
</details>

<details>
<summary><b>Is it risky to inherit from <code>std::stack</code>?</b></summary>
<br/>

Its destructor isn't `virtual`, so deleting a `MutantStack` through a `std::stack *` is undefined behaviour (see [cpp04](../cpp04/README.md)). Used normally, as here, it's fine.
</details>

---

## 🚀 How to Compile & Run

Each exercise has its own **Makefile** (`all`, `clean`, `fclean`, `re`).

```bash
cd cpp08/ex00 && make && ./easyfind
cd cpp08/ex01 && make && ./ex01
cd cpp08/ex02 && make && ./ex02
```

Check for leaks on macOS:
```bash
leaks --atExit -- ./ex02
```

---

<div align="center">

<table>
  <tr>
    <td align="left" width="33%"><a href="../cpp07/README.md">⬅ cpp07</a></td>
    <td align="center" width="33%"><a href="../README.md">🏠 All modules</a></td>
    <td align="right" width="33%"><a href="../cpp09/README.md">cpp09 ➡</a></td>
  </tr>
</table>

<sub>Made with ☕ at <b>42 Abu Dhabi</b></sub>

</div>
