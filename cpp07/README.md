<div align="center">

<sub><a href="../README.md">⬅ Back to all modules</a></sub>

# 🧩 CPP Module 07

### C++ templates

<p>
  <img src="https://img.shields.io/badge/module-07-d4a72c?style=for-the-badge" alt="module 07"/>
  <img src="https://img.shields.io/badge/C%2B%2B-98-00599C?style=for-the-badge" alt="C++ 98"/>
  <img src="https://img.shields.io/badge/exercises-3-555555?style=for-the-badge" alt="exercises 3"/>
  <img src="https://img.shields.io/badge/status-complete-2ea44f?style=for-the-badge" alt="status complete"/>
</p>

<p>
  <img src="https://img.shields.io/badge/-function%20templates-d4a72c?style=flat-square" alt="function templates"/> <img src="https://img.shields.io/badge/-class%20templates-d4a72c?style=flat-square" alt="class templates"/> <img src="https://img.shields.io/badge/-instantiation-d4a72c?style=flat-square" alt="instantiation"/> <img src="https://img.shields.io/badge/-deep%20copy-d4a72c?style=flat-square" alt="deep copy"/>
</p>

</div>

> This module covers **templates**: write the code **once**, and let the compiler
> build a version for every type you use. It starts with three small functions,
> moves on to a function that takes another function, and ends with a complete class.

<div align="center">

**[📂 Exercises](#-exercises-at-a-glance)** &nbsp;•&nbsp; **[📘 Concepts](#-concepts-explained)** &nbsp;•&nbsp; **[🎓 Evaluation](#-evaluation-questions)** &nbsp;•&nbsp; **[🚀 Compile & Run](#-how-to-compile--run)**

</div>

---

## 📂 Exercises at a Glance

| Exercise | Name | Description | Key Concepts |
| :--- | :--- | :--- | :--- |
| **ex00** | Start with a few functions | `swap`, `min` and `max` for any type | Function templates, type deduction, `::` |
| **ex01** | Iter | Call a function on every element of any array | Function as a parameter, `const` deduction |
| **ex02** | Array | A safe array class that works for any type | Class templates, `new[]`, deep copy, exceptions |

All three exercises compile with `c++ -Wall -Wextra -Werror -std=c++98`.

---

### 💡 Key Concept: a template is a cookie cutter

A template is **not** a function or a class. It's the **mould** the compiler uses to make them.

```mermaid
flowchart LR
    T["🍪 <b>The template</b><br/>template ‹typename T›<br/>void swap(T &a, T &b)"]
    T -- "T = int" --> A["swap‹int›<br/>(int &a, int &b)"]
    T -- "T = std::string" --> B["swap‹std::string›<br/>(std::string &a, std::string &b)"]
    T -. "never used with float" .-> C["nothing is generated"]
```

- The **mould** is what you write, once.
- The **cookies** are the real functions, made by the compiler **at compile time**.
- No order, no cookie: a version you never use is never generated.

---

## 🔹 ex00 · Start with a few functions

```cpp
template <typename T>
void swap(T &a, T &b)
{
	T tmp = a;
	a = b;
	b = tmp;
}

template <typename T>
const T &min(const T &a, const T &b) { return (a < b ? a : b); }

template <typename T>
const T &max(const T &a, const T &b) { return (a > b ? a : b); }
```

**`swap`, step by step** (with `a = 2` and `b = 3`):

```
                   a       b      tmp
                 ┌───┐   ┌───┐   ┌───┐
 start           │ 2 │   │ 3 │   │   │
                 ├───┤   ├───┤   ├───┤
 T tmp = a;      │ 2 │   │ 3 │   │ 2 │   ← keep a safe copy of a
                 ├───┤   ├───┤   ├───┤
 a = b;          │ 3 │   │ 3 │   │ 2 │   ← a is overwritten
                 ├───┤   ├───┤   ├───┤
 b = tmp;        │ 3 │   │ 2 │   │ 2 │   ← b gets the old a
                 └───┘   └───┘   └───┘
```

**How it works**
- `swap` takes `T &` because it must change the **original** variables, not copies of them.
- `min` and `max` take `const T &`: nothing is copied and nothing can be modified.
- **Equal values return the second one**, as the subject asks. If `a == b`, then `a < b` is false, so the answer is `b`. With `<=` it would wrongly be `a`.
- The last two lines of the test prove it by comparing **addresses**, since the values are the same.

```bash
$ ./whatever
a = 3, b = 2
min( a, b ) = 2
max( a, b ) = 3
c = chaine2, d = chaine1
min( c, d ) = chaine1
max( c, d ) = chaine2
min returns second: 1
max returns second: 1
```

---

## 🔹 ex01 · Iter

```cpp
template <typename T, typename F>
void iter(T *array, const std::size_t length, F func)
{
	for (std::size_t i = 0; i < length; i++)
		func(array[i]);
}
```

`iter` is a **conveyor belt**: every element passes through the function you give it.

```
 ::iter(numbers, 4, doubleValue<int>);

   before    ┌───┬───┬───┬───┐
             │ 1 │ 2 │ 3 │ 4 │
             └─┬─┴─┬─┴─┬─┴─┬─┘
               ▼   ▼   ▼   ▼
             doubleValue<int>( )      ← called once per element
               ▼   ▼   ▼   ▼
             ┌───┬───┬───┬───┐
   after     │ 2 │ 4 │ 6 │ 8 │
             └───┴───┴───┴───┘
```

**How it works**
- `T` is the type of the **elements**, `F` is the type of the **function**. The compiler finds both on its own.
- The length has to be passed, because an array given to a function becomes a plain **pointer**, and a pointer doesn't know how many elements follow it.
- `print<int>` is an **instantiated** function template: a real function with an address. `print` alone is only a mould, so it can't be passed.

**The tricky part: `const` and non-`const`**

`T` takes the `const` with it, so one `iter` handles both cases:

| Array | `T` becomes | `print<...>` (`const T &`) | `doubleValue<...>` (`T &`) |
| :--- | :--- | :---: | :---: |
| `int numbers[]` | `int` | ✅ reads | ✅ modifies |
| `const double constants[]` | `const double` | ✅ reads | ❌ compile error |

The ❌ is a good thing: the compiler refuses to modify something that was declared `const`.

```bash
$ ./iter
int array:         1 2 3 4
after doubleValue: 2 4 6 8
string array:      hello! 42! Abu Dhabi!
const array:       3.14 2.71 1.41
```

---

## 🔹 ex02 · Array

`Array<T>` wraps `new[]` and `delete[]` in a class that knows its size, checks every access and copies itself properly.

```mermaid
classDiagram
    class Array~T~ {
        -T* _data
        -unsigned int _size
        +Array()
        +Array(unsigned int n)
        +Array(const Array &other)
        +operator=(const Array &other)
        +operator[](unsigned int index)
        +size() unsigned int
        +~Array()
    }
```

What `Array<int> numbers(5);` looks like in memory:

```
        STACK                              HEAP  (made by new int[5]())
 ┌──────────────────┐                ┌─────┬─────┬─────┬─────┬─────┐
 │ numbers          │        ┌─────► │  0  │  0  │  0  │  0  │  0  │
 │   _data  ●───────┼────────┘       └─────┴─────┴─────┴─────┴─────┘
 │   _size  5       │                  [0]   [1]   [2]   [3]   [4]
 └──────────────────┘
```

| Member | What it does |
| :--- | :--- |
| `Array()` | Empty array: `_data = NULL`, `_size = 0`, nothing is allocated |
| `Array(unsigned int n)` | `new T[n]()`: exactly `n` elements, initialized by default |
| `Array(const Array &)` | Starts empty, then reuses `operator=` |
| `operator=` | Deep copy, safe for `a = a` |
| `operator[]` | Throws `std::out_of_range` if the index isn't valid |
| `operator[] const` | Same check, but read-only: used by `const Array` |
| `size() const` | Number of elements, never modifies the object |
| `~Array()` | `delete[] _data` (safe on `NULL`) |

**Every access goes through a guard:**

```
 index:       -1       0     1     2     3     4       5
                    ┌─────┬─────┬─────┬─────┬─────┐
              ❌    │  ✔  │  ✔  │  ✔  │  ✔  │  ✔  │    ❌
                    └─────┴─────┴─────┴─────┴─────┘
             throw           index < _size             throw
```

One test, `index >= _size`, is enough for both sides. The index is `unsigned`, so `-1` becomes `4294967295`, which is far bigger than any size.

```bash
$ ./array
--- Constructors ---
empty (size 0):
numbers (size 5): [0] [0] [0] [0] [0]
...
--- Deep copy ---
numbers (size 5): [999] [10] [20] [30] [40]
copy (size 5): [0] [-1] [20] [30] [40]
assigned (size 5): [0] [10] [20] [30] [40]
--- Out of bounds ---
index 4: 40
index 5: exception: Array: index out of bounds
index -1: exception: Array: index out of bounds
...
```

`main_subject.cpp` is a second test: 750 random values compared against a plain array. See [how to compile it](#-the-second-test-main_subjectcpp).

---

## 📘 Concepts explained

### 1. What problem do templates solve?
Without templates, every type needs its own copy of the same code:
```cpp
void swap(int &a, int &b)                 { int tmp = a;         a = b; b = tmp; }
void swap(double &a, double &b)           { double tmp = a;      a = b; b = tmp; }
void swap(std::string &a, std::string &b) { std::string tmp = a; a = b; b = tmp; }
// ...and one more for every new type 😩
```
Only the **type** changes, so the type becomes a **parameter**:
```cpp
template <typename T>      // "T is a type, I'll tell you which one later"
void swap(T &a, T &b) { T tmp = a; a = b; b = tmp; }
```
`T` is just a name, like the name of a variable. `typename` and `class` mean the same thing here.

### 2. Instantiation: from mould to real code
**Instantiation** is the moment the compiler replaces `T` with a real type and generates the function.

```mermaid
flowchart TD
    A["::swap(a, b);"] --> B{"What type are a and b?"}
    B -- "both int" --> C["T = int"]
    C --> D{"Does swap‹int›<br/>already exist?"}
    D -- no --> E["Generate swap‹int›"] --> F["Call it"]
    D -- yes --> F
    B -- "two different types" --> G["❌ compile error<br/>T can't be two types at once"]
```

The ex00 `main` uses 3 templates with 2 types, so the compiler generates **6 real functions**: `swap`, `min` and `max` for `int`, then again for `std::string`. You can see them yourself:
```bash
make && nm -C main.o | grep -E "swap|min|max"
```
It all happens at **compile time**, so templates cost nothing while the program runs.

### 3. Type deduction
| Call | Result |
| :--- | :--- |
| `::min(2, 3)` | ✅ `T = int` |
| `::min(2, 3.5)` | ❌ `int` or `double`? The compiler won't choose for you |
| `::min<double>(2, 3.5)` | ✅ you chose: `T = double` |

For a **class** template you always write the type yourself: `Array<int>`, `Array<std::string>`.

⚠️ `min` and `max` return a **reference**. With temporary values, use the result right away and don't keep the reference: the temporaries are destroyed at the end of the line.

### 4. What does `T` need to support?
A template works with any type **that can do what the code asks of it**:

| Template | `T` must have |
| :--- | :--- |
| `swap` | copy constructor and `operator=` |
| `min` | `operator<` |
| `max` | `operator>` |
| `Array<T>` | default constructor and `operator=` |

```cpp
struct Point { int x; };
Point a = {1}, b = {2};
::swap(a, b);      // ✅ a struct can be copied
::min(a, b);       // ❌ error: no operator< for Point
```

### 5. Why the `::` in `::swap` and `::min`?
The standard library already has `std::swap`, `std::min` and `std::max`. When an argument is a `std::string`, the compiler **also** looks inside `std`, the namespace of its type. This is called **ADL** (Argument-Dependent Lookup).

```
 min(c, d)                              ::min(c, d)
     │                                       │
     ├──► our min      ┐                     └──► our min  ✅
     │                 ├─ ❌ ambiguous
     └──► std::min     ┘
```
`::` means "look in the **global** scope only", so there's no doubt.

### 6. Why is the code in the header?
Each `.cpp` file is compiled **alone**. To make a cookie, the compiler must see the **whole mould** at that moment.

```mermaid
flowchart LR
    subgraph bad["❌ template body in a .cpp"]
        A1["main.cpp<br/>needs id‹int›"] --> L1["linker"]
        A2["id.cpp<br/>has the mould,<br/>no one orders id‹int›"] --> L1
        L1 --> E1["undefined reference"]
    end
    subgraph good["✅ template body in the header"]
        B1["main.cpp<br/>sees the whole mould"] --> B2["generates what it needs"] --> B3["works"]
    end
```

**Then why `Array.tpp`?** The module forbids function implementations in headers, except for function templates. So:
- `Array.hpp` holds the **declarations**: what the class can do.
- `Array.tpp` holds the **implementations**: how it does it.
- The last line of `Array.hpp` is `#include "Array.tpp"`, so the compiler still sees everything.

⚠️ Never add the `.tpp` to `SRCS`: it's included, not compiled on its own.

### 7. `new int` vs. `new int()` (the tip in ex02)
```
 new int[4]      ┌──────┬──────┬──────┬──────┐
                 │  ??  │  ??  │  ??  │  ??  │   garbage: whatever was there before
                 └──────┴──────┴──────┴──────┘
 new int[4]()    ┌──────┬──────┬──────┬──────┐
                 │  0   │  0   │  0   │  0   │   value-initialized
                 └──────┴──────┴──────┴──────┘
```
The empty `()` asks for **value-initialization**: numbers become `0`, pointers become `NULL`, and classes use their default constructor.

### 8. Shallow copy vs. deep copy
If you don't write a copy constructor, the compiler copies the members one by one, **including the pointer**:

```
 ❌ SHALLOW: only the pointer is copied, both share the same memory

   a ┌─────────┐
     │ _data ●─┼──┐    ┌───┬───┬───┐
     └─────────┘  ├──► │ 1 │ 2 │ 3 │
   b ┌─────────┐  │    └───┴───┴───┘
     │ _data ●─┼──┘
     └─────────┘

 ✅ DEEP: the elements are copied, each one has its own memory

   a ┌─────────┐       ┌───┬───┬───┐
     │ _data ●─┼─────► │ 1 │ 2 │ 3 │
     └─────────┘       └───┴───┴───┘
   b ┌─────────┐       ┌───┬───┬───┐
     │ _data ●─┼─────► │ 1 │ 2 │ 3 │
     └─────────┘       └───┴───┴───┘
```
With a shallow copy, changing `a` changes `b` too, and both destructors `delete[]` the same memory: a **double free**.

### 9. Inside `operator=`: the order matters
```mermaid
flowchart TD
    A["a = b"] --> B{"Same object?<br/>this == &other"}
    B -- yes --> Z["return *this"]
    B -- no --> C["1️⃣ allocate the new memory"]
    C --> D["2️⃣ copy the elements into it"]
    D --> E["3️⃣ delete[] the old memory"]
    E --> F["4️⃣ store the new pointer and size"]
    F --> Z
```
- **Why allocate first?** If `new` fails, it throws, and `a` still has its old data. If we deleted first, `a` would be left pointing to freed memory.
- **Why check for `a = a`?** There's nothing to do, so we skip a useless allocation and copy.
- **Why does the copy constructor set `_data(NULL)` first?** It calls `operator=`, which runs `delete[] _data`. On `NULL` that's safe. On an uninitialized pointer it would crash.

### 10. Why two versions of `operator[]`?
```cpp
T       &operator[](unsigned int index);          // numbers[0] = 42;   read and write
const T &operator[](unsigned int index) const;    // const Array: read only
```
A `const` object can only call `const` member functions. Without the second version, a function that takes `const Array<T> &` couldn't read a single element.

### 11. Two small traps in C++98
```cpp
Array<int> a = 5;          // ❌ refused: the constructor is explicit, write a(5)
Array<Array<int>> b(2);    // ❌ C++98 reads >> as an operator
Array<Array<int> > c(2);   // ✅ add a space
```

---

## 🎓 Evaluation questions

Try to answer before you open them 👇

<details>
<summary><b>What's the difference between a template and a function?</b></summary>
<br/>

A template is a mould and generates no code by itself. The compiler creates a real function from it when you use it with a type.
</details>

<details>
<summary><b>Are templates resolved at compile time or at run time?</b></summary>
<br/>

At compile time. It's different from `virtual` functions (cpp04), where the choice is made while the program runs.
</details>

<details>
<summary><b>Why does <code>min</code> use <code>&lt;</code> and not <code>&lt;=</code>?</b></summary>
<br/>

When both values are equal, the subject wants the second one. `a < b` is then false, so `b` is returned.
</details>

<details>
<summary><b>In <code>iter</code>, why <code>typename F</code> instead of <code>void (*func)(T &)</code>?</b></summary>
<br/>

With an `int` array, that pointer type only accepts functions taking `int &`, so `print<int>`, which takes `const int &`, would be refused. `F` accepts both.
</details>

<details>
<summary><b>What happens if I write <code>numbers[-2]</code>?</b></summary>
<br/>

`-2` is converted to `unsigned int` and becomes a huge number. It's bigger than `_size`, so `std::out_of_range` is thrown.
</details>

<details>
<summary><b>Why <code>std::out_of_range</code> when the subject says <code>std::exception</code>?</b></summary>
<br/>

It inherits from `std::exception`, so `catch (const std::exception &e)` catches it, and it carries a clear message.
</details>

<details>
<summary><b>Why <code>delete[]</code> and not <code>delete</code>?</b></summary>
<br/>

Memory from `new[]` must be released with `delete[]`, which destroys every element. Mixing them is undefined behaviour.
</details>

---

## 🚀 How to Compile & Run

Each exercise has its own **Makefile** (`all`, `clean`, `fclean`, `re`).

```bash
cd cpp07/ex00 && make && ./whatever
cd cpp07/ex01 && make && ./iter
cd cpp07/ex02 && make && ./array
```

### 🧪 The second test: `main_subject.cpp`

The Makefile compiles `main.cpp` by default. To use `main_subject.cpp` instead, give `make` another value for `SRCS`. The Makefile itself doesn't change:

```bash
cd cpp07/ex02
make SRCS=main_subject.cpp re     # build with main_subject.cpp
./array                           # run it
```

Expected output:
```
Array: index out of bounds        ← numbers[-2]
Array: index out of bounds        ← numbers[MAX_VAL]
```
These two lines mean it **passed**: both invalid accesses were caught. If a value were copied wrongly, it would print `didn't save the same value!!`.

| Command | What it does |
| :--- | :--- |
| `make SRCS=main_subject.cpp re` | build the subject's test |
| `make re` | go back to the normal `main.cpp` |
| `make fclean && make SRCS=main_subject.cpp fclean` | clean everything: each `fclean` only removes the `.o` of its own `SRCS` |

⚠️ Both tests build a program with the **same name**, `array`. Use `re` when you switch, so you don't run the old one by mistake.

Check for leaks on macOS:
```bash
leaks --atExit -- ./array
```

---

<div align="center">

<table>
  <tr>
    <td align="left" width="33%"><a href="../cpp06/README.md">⬅ cpp06</a></td>
    <td align="center" width="33%"><a href="../README.md">🏠 All modules</a></td>
    <td align="right" width="33%"><a href="../cpp08/README.md">cpp08 ➡</a></td>
  </tr>
</table>

<sub>Made with ☕ at <b>42 Abu Dhabi</b></sub>

</div>
