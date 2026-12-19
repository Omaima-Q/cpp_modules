<div align="center">

<sub><a href="../README.md">⬅ Back to all modules</a></sub>

# 🔢 CPP Module 02

### Ad-hoc polymorphism, operator overloading, Orthodox Canonical Form

<p>
  <img src="https://img.shields.io/badge/module-02-d29922?style=for-the-badge" alt="module 02"/>
  <img src="https://img.shields.io/badge/C%2B%2B-98-00599C?style=for-the-badge" alt="C++ 98"/>
  <img src="https://img.shields.io/badge/exercises-4-555555?style=for-the-badge" alt="exercises 4"/>
  <img src="https://img.shields.io/badge/status-complete-2ea44f?style=for-the-badge" alt="status complete"/>
</p>

<p>
  <img src="https://img.shields.io/badge/-operator%20overloading-d29922?style=flat-square" alt="operator overloading"/> <img src="https://img.shields.io/badge/-canonical%20form-d29922?style=flat-square" alt="canonical form"/> <img src="https://img.shields.io/badge/-fixed--point-d29922?style=flat-square" alt="fixed-point"/>
</p>

</div>

> This module builds a **fixed-point number** class step by step. Along the way
> it introduces the **Orthodox Canonical Form**, which every class from now on must follow,
> and **operator overloading**.

<div align="center">

**[📂 Exercises](#-exercises-at-a-glance)** &nbsp;•&nbsp; **[📘 Concepts](#-concepts-explained)** &nbsp;•&nbsp; **[🚀 Compile & Run](#-how-to-compile--run)**

</div>

---

## 📂 Exercises at a Glance

| Exercise | Name | Description | Key Concepts |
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

## 🔹 ex00 · My First Class in Orthodox Canonical Form
`Fixed` holds an `int _value` and a `static const int _fracBits = 8`, with `getRawBits()` / `setRawBits()`.

## 🔹 ex01 · Towards a more useful fixed-point number class
Adds constructors from `int` and `float`, plus `toFloat()` / `toInt()`, and
`operator<<` so `std::cout << fixed` prints its float value.

## 🔹 ex02 · Now we're talking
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

## 🔹 ex03 · BSP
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

## 📘 Concepts explained

### 1. When is each canonical member called?
```cpp
Fixed a;            // Default constructor
Fixed b(a);         // Copy constructor      (b is NEW, built from a)
Fixed c = a;        // Copy constructor too! (c is NEW; this is not assignment)
c = b;              // Copy assignment       (c ALREADY EXISTS, it gets b's value)
void f(Fixed x);    // passing by value → copy constructor
                    // end of scope → Destructor for each object
```
**Rule of thumb:** a *new* object being built is the **copy constructor**; an *existing* object being overwritten is the **assignment operator**.

### 2. Why the copy assignment checks `this != &other` and returns `*this`
```cpp
Fixed& Fixed::operator=(const Fixed& other) {
    if (this != &other)          // guards against self-assignment: a = a;
        _value = other._value;
    return *this;                // returns a reference so chaining works: a = b = c;
}
```
- **Self-assignment check:** here it only saves work. In classes that own memory (see cpp04's `Brain`), skipping the check could free the data *before* copying it.
- **Returning `Fixed&`:** `a = b = c` is read as `a = (b = c)`, so `(b = c)` has to give back `b`.

### 3. Operator overloading
**Ad-hoc polymorphism**: the same symbol (`+`, `<`, `<<`…) does different work depending on the types involved. An operator is just a function with a special name:
```cpp
a + b      ⟺   a.operator+(b)          // member function
a < b      ⟺   a.operator<(b)
std::cout << a   ⟺   operator<<(std::cout, a)   // non-member function
```
**Why is `operator<<` *not* a member?** For a member operator, the object on the **left** of the operator is `this`. In `std::cout << a`, the left side is `std::ostream`, which isn't our class, so it has to be a free function:
```cpp
std::ostream& operator<<(std::ostream& out, const Fixed& f) {
    out << f.toFloat();
    return out;              // returned so chaining works: std::cout << a << b << std::endl;
}
```

### 4. Function overloading
Several functions can share **the same name** as long as their **parameters differ**. The compiler picks one from the argument types:
```cpp
Fixed(void);            Fixed a;
Fixed(const int n);     Fixed b(10);       // int constructor
Fixed(const float f);   Fixed c(42.42f);   // float constructor
```
The same applies to `min`: there's one version for `Fixed&` and one for `const Fixed&`, so it works on both kinds of object.

### 5. Pre- vs. post-increment
```cpp
Fixed& operator++();      // ++a : increments, returns ITSELF (reference)
Fixed  operator++(int);   // a++ : the dummy int only tells the two versions apart
```
```cpp
Fixed Fixed::operator++(int) {
    Fixed old(*this);   // 1. save a copy
    _value += 1;        // 2. change myself
    return old;         // 3. return the OLD value (by value: old is a local variable)
}
```
```
a = 5   →   b = a++;   →   b = 5, a = 6
a = 5   →   b = ++a;   →   b = 6, a = 6
```

### 6. Fixed-point in binary
With 8 fractional bits, the number `10.5` is stored as `10.5 × 256 = 2688`:
```
            integer part (24 bits)            fraction (8 bits)
 2688 = 0000 0000 0000 0000 0000 1010  .  1000 0000
                                  =10        =0.5 (128/256)
```
- **Fixed-point** = the dot is always in the same place. It's exact and fast, but has limited range and precision.
- **Floating-point** (`float`) = the dot "floats". It has a huge range, but small rounding errors.

### 7. `static` member functions
`Fixed::min(a, b)` belongs to the class, not to one object, so it has no `this`. It's called as `Fixed::min(a, b)`.

### 8. `const` attributes (ex03)
`Point` has `Fixed const _x, _y;`. A `const` attribute can **only be set in the initialization list**:
```cpp
Point::Point(const float x, const float y) : _x(x), _y(y) {}
```
Copy assignment can't change `_x` / `_y`, so `Point::operator=` can't really copy anything. This is a known quirk of the exercise.

---

## 🚀 How to Compile & Run

```bash
cd cpp02/ex00 && make && ./fixed
cd cpp02/ex01 && make && ./fixed
cd cpp02/ex02 && make && ./fixed
cd cpp02/ex03 && make && ./bsp
```

---

<div align="center">

<table>
  <tr>
    <td align="left" width="33%"><a href="../cpp01/README.md">⬅ cpp01</a></td>
    <td align="center" width="33%"><a href="../README.md">🏠 All modules</a></td>
    <td align="right" width="33%"><a href="../cpp03/README.md">cpp03 ➡</a></td>
  </tr>
</table>

<sub>Made with ☕ at <b>42 Abu Dhabi</b></sub>

</div>
