# CPP Module 02 - Ad-hoc polymorphism, operator overloading, Orthodox Canonical Form

This module builds a **fixed-point number** class step by step. Along the way
it introduces the **Orthodox Canonical Form**, which every class from now on must follow,
and **operator overloading**.

## 📂 Projects Overview

| Cpp02 | Name | Description | Key Concepts |
| :--- | :--- | :--- | :--- |
| **ex00** | My First Class in Orthodox Canonical Form | A `Fixed` class with raw bits only | Default / copy constructor, copy assignment, destructor |
| **ex01** | Towards a more useful fixed-point number class | Build from `int` / `float`, convert back | Bit shifting, `roundf`, `operator<<` |
| **ex02** | Now we're talking | Comparison, arithmetic and increment operators | Operator overloading, pre- vs. post-increment, `static` `min` / `max` |
| **ex03** | BSP | Is a point inside a triangle? | Using `Fixed` in a real algorithm, `const` members |

All exercises compile with `c++ -Wall -Wextra -Werror -std=c++98`.

---

### 💡 Key Concept: Orthodox Canonical Form

Every class must define these four members:
```cpp
Fixed();                               // default constructor
Fixed(const Fixed& other);             // copy constructor
Fixed& operator=(const Fixed& other);  // copy assignment operator
~Fixed();                              // destructor
```
Each one prints a message (`"Copy constructor called"`…), so you can follow
**exactly when** objects are created, copied and destroyed.

### 💡 Key Concept: Fixed-point numbers

A fixed-point number stores a real value in a plain `int`, with the lowest **8 bits** holding the fractional part.
```
stored value = real value × 2^8   (= real value × 256)
```
| Conversion | Code |
| :--- | :--- |
| int → fixed | `value << 8` (here written `value * (1 << 8)`) |
| float → fixed | `roundf(value * (1 << 8))` |
| fixed → float | `(float)_value / (1 << 8)` |
| fixed → int | `_value >> 8` |

The smallest step is therefore `1 / 256 = 0.00390625`.

---

## ex00 - My First Class in Orthodox Canonical Form
`Fixed` holds an `int _value` and a `static const int _fracBits = 8`, with `getRawBits()` / `setRawBits()`.

## ex01 - Towards a more useful fixed-point number class
Adds constructors from `int` and `float`, plus `toFloat()` / `toInt()`, and
`operator<<` so `std::cout << fixed` prints its float value.

## ex02 - Now we're talking
- **Comparison:** `>  <  >=  <=  ==  !=` compare the raw values directly.
- **Arithmetic:** `+ -` work on the raw values; `* /` go through `toFloat()`.
- **Increment / decrement** change the raw value by **1**, which is the smallest step (ε = 1/256):
  - `++a` (pre) changes the object and returns **a reference to it**.
  - `a++` (post) saves a copy, changes the object, and returns **the old copy**. The dummy `int` parameter is how C++ tells the two apart.
- **`static min / max`** each have a normal and a `const` overload.

```bash
$ ./fixed      # (constructor messages removed)
0
0.00390625
0.00390625
0.00390625
0.0078125
10.1016
10.1016
```

## ex03 - BSP
`bsp(a, b, c, point)` returns `true` only if `point` is **strictly inside** triangle `abc`.
- `Point` stores two `Fixed const` coordinates (`_x`, `_y`), so a point can't change after it's built.
- For each edge, a **cross product** tells which side of the edge the point is on.
  If the point is on the same side of all three edges, it's inside.
  If any cross product is `0`, the point is **on an edge or a vertex**, which counts as outside.

```bash
$ ./bsp        # (constructor messages removed)
point clearly inside: true (expected true) -> OK
point clearly outside: false (expected false) -> OK
point on an edge: false (expected false) -> OK
point on a vertex: false (expected false) -> OK
point just outside a vertex: false (expected false) -> OK
point just inside near a vertex: true (expected true) -> OK
```

---

### 🚀 How to Compile & Run

```bash
cd cpp02/ex00 && make && ./fixed
cd cpp02/ex01 && make && ./fixed
cd cpp02/ex02 && make && ./fixed
cd cpp02/ex03 && make && ./bsp
```
