<div align="center">

<sub><a href="../README.md">⬅ Back to all modules</a></sub>

# 🔄 CPP Module 06

### C++ casts

<p>
  <img src="https://img.shields.io/badge/module-06-0598bc?style=for-the-badge" alt="module 06"/>
  <img src="https://img.shields.io/badge/C%2B%2B-98-00599C?style=for-the-badge" alt="C++ 98"/>
  <img src="https://img.shields.io/badge/exercises-3-555555?style=for-the-badge" alt="exercises 3"/>
  <img src="https://img.shields.io/badge/status-complete-2ea44f?style=for-the-badge" alt="status complete"/>
</p>

<p>
  <img src="https://img.shields.io/badge/-static__cast-0598bc?style=flat-square" alt="static_cast"/> <img src="https://img.shields.io/badge/-reinterpret__cast-0598bc?style=flat-square" alt="reinterpret_cast"/> <img src="https://img.shields.io/badge/-dynamic__cast-0598bc?style=flat-square" alt="dynamic_cast"/>
</p>

</div>

> This module covers the **C++ cast operators**. C has a single `(type)value`
> cast; C++ splits it into separate casts, each with its own purpose and rules,
> so the intent of each conversion is visible in the code and checked by the compiler.

<div align="center">

**[📂 Exercises](#-exercises-at-a-glance)** &nbsp;•&nbsp; **[📘 Concepts](#-concepts-explained)** &nbsp;•&nbsp; **[🚀 Compile & Run](#-how-to-compile--run)**

</div>

---

## 📂 Exercises at a Glance

| Exercise | Name | Description | Key Concepts |
| :--- | :--- | :--- | :--- |
| **ex00** | Conversion of scalar types | Detect a literal's type and convert it to `char`, `int`, `float` and `double` | `static_cast`, `numeric_limits`, NaN / infinity |
| **ex01** | Serialization | Turn a pointer into an integer and back | `reinterpret_cast`, `uintptr_t` |
| **ex02** | Identify real type | Find the real type of a `Base*` / `Base&` without `typeid` | `dynamic_cast`, polymorphism, `std::bad_cast` |

All three exercises compile with `c++ -Wall -Wextra -Werror -std=c++98`.

---

## 🔹 ex00 · Conversion of scalar types

`ScalarConverter::convert(literal)` takes a string written as a C++ literal,
**detects its type**, converts it **explicitly** to the other three scalar types,
and prints the four results.

| Input form | Detected as | Examples |
| :--- | :--- | :--- |
| `'c'` or a single non-digit printable char | `char` | `'a'`, `*` |
| optional sign + digits | `int` | `0`, `-42` |
| decimal number ending in `f` | `float` | `4.2f`, `-0.5f` |
| decimal number with one dot | `double` | `4.2`, `.5` |
| pseudo-literals | `float` / `double` | `nanf`, `+inff`, `-inff` / `nan`, `+inf`, `-inf` |

**How it works**
- `ScalarConverter` **can't be instantiated**: its constructors, copy operator and destructor are all `private`. It only exists to hold the static `convert` function.
- Type detection runs in a fixed order: pseudo-literals → char → int → float → double → invalid.
- Strings are parsed with `strtol` / `strtod`, and `errno == ERANGE` catches overflow.
- Range checks happen **before** each cast, because casting an out-of-range double to `int` or `char` is undefined behaviour. Values that don't fit print `impossible`.
- Chars that can't be printed (e.g. `0`) print `Non displayable`.
- NaN is detected with `v != v` (NaN is the only value not equal to itself), since `std::isnan` is C++11.

```bash
$ ./convert 42.0f          $ ./convert nan
char: '*'                  char: impossible
int: 42                    int: impossible
float: 42.0f               float: nanf
double: 42.0               double: nan
```

---

## 🔹 ex01 · Serialization

`Serializer::serialize(Data*)` turns a pointer into a `uintptr_t`, and
`Serializer::deserialize(uintptr_t)` turns it back into a `Data*`.
The test checks that the pointer you get back **equals the original**, and reads the struct through it.

- A pointer and an integer are **unrelated types**: only `reinterpret_cast` can convert between them. It doesn't change any bits; it reads the same bits as another type.
- `uintptr_t` is an unsigned integer guaranteed to be big enough to hold a pointer. It comes from `<stdint.h>`, because `<cstdint>` is C++11.
- `Serializer` can't be instantiated either.

```bash
$ ./serializer
Original address:      0x16f27e8f0
Serialized (uintptr_t): 6159853808
Deserialized address:  0x16f27e8f0
OK: pointers compare equal
Data through deserialized pointer: id=42, name=Marvin, value=4.2
```

---

## 🔹 ex02 · Identify real type

`generate()` randomly creates an `A`, `B` or `C` (all derive from `Base`) and
returns it as a `Base*`. `identify()` then finds the real type **without `typeid`**.

- `Base` has a **virtual destructor**. That makes it polymorphic, which `dynamic_cast` requires, and lets `delete` on a `Base*` destroy the derived object properly.
- `identify(Base* p)`: a failed `dynamic_cast` on a pointer **returns `NULL`**.
- `identify(Base& p)`: a reference can't be NULL, so a failed `dynamic_cast` **throws `std::bad_cast`**. It's caught as `std::exception&`, so `<typeinfo>` isn't needed. No pointer is used inside this function.

```bash
$ ./identify
--- Test 1 ---
[generate] created B
identify(Base*): B
identify(Base&): B
...
```

---

### 💡 Key Concept: the C++ casts

| Cast | Used for | Checked | Used in |
| :--- | :--- | :--- | :--- |
| `static_cast` | Well-defined conversions between related types (numbers, up/down a class hierarchy without a check) | Compile time | ex00 |
| `reinterpret_cast` | Reads the same bits as an unrelated type (pointer ↔ integer) | Not at all: the programmer is responsible | ex01 |
| `dynamic_cast` | Safe downcast in a polymorphic hierarchy | Run time: `NULL` or `std::bad_cast` on failure | ex02 |
| `const_cast` | Adds or removes `const` | Compile time | - |

---

## 📘 Concepts explained

### 1. Implicit vs. explicit conversion
```cpp
int    i = 42;
double d = i;        // implicit: safe "promotion", no information lost
int    j = 3.99;     // implicit: compiles (maybe with a warning) → j = 3, the decimals are lost silently
int    k = static_cast<int>(3.99);   // explicit: same result, but the intent is VISIBLE
```
An **explicit** cast tells both the compiler and the reader: "I know this conversion may lose data, and I mean it."

### 2. Why not just use the C cast `(int)x`?
A C-style cast quietly tries `static_cast`, `const_cast` and `reinterpret_cast` until one works. That means it can do something **dangerous** without any warning:
```cpp
const Data* p = ...;
long  n = (long)p;        // C cast: turns a pointer into a number, silently
Data* q = (Data*)p;       // C cast: also removes const, silently
```
C++ casts are **specific**, easy to **search for** (`grep static_cast`), and the compiler **refuses** a conversion the chosen cast isn't allowed to do.

### 3. `static_cast` (ex00)
For conversions **between related types** that the compiler can check:
```cpp
double d = 42.7;
int    i = static_cast<int>(d);      // 42
char   c = static_cast<char>(i);     // '*'
float  f = static_cast<float>(d);    // 42.7f

Base* b = new A;
A*    a = static_cast<A*>(b);        // downcast with NO run-time check: you must be sure!
```
⚠️ A `static_cast` that's **out of range** (`static_cast<int>(1e20)`) is undefined behaviour. That's why ex00 checks the range first.

### 4. `reinterpret_cast` and `uintptr_t` (ex01)

#### 4.1 A pointer is just a number
Memory is a long row of numbered boxes (bytes). A **pointer** holds the **number of the box** where an object starts: its *address*.

```
 address:   ...  0x16f27e8f0   0x16f27e8f8           0x16f27e910  ...
                ┌─────────────┬─────────────────────┬─────────────┐
 memory:        │ id = 42     │ name = "Marvin"     │ value = 4.2 │   ← the Data struct (40 bytes)
                │ (+4 pad)    │ (std::string, 24 B) │             │
                └─────────────┴─────────────────────┴─────────────┘
                 ▲
 Data* ptr = 0x16f27e8f0   (ptr only stores this number: where the struct STARTS)
```
On a 64-bit machine an address is a 64-bit number, so a pointer is just **64 bits**. What makes it a pointer is its **type** (`Data*`), which tells the compiler "these bits are the address of a `Data`".

#### 4.2 What "reinterpret" means
**To reinterpret** = keep the **same bits**, but **read them as a different type**.
`reinterpret_cast<uintptr_t>(ptr)` means: "take the 64 bits inside `ptr` and, from now on, treat them as a plain unsigned integer instead of an address."

Compare this with `static_cast`, which **converts the value** and produces **different bits**:

```
 static_cast<int>(4.2)          → the VALUE is converted, the BITS change
   double 4.2 : 0100 0000 0001 0000 1100 1100 ... (IEEE 754 encoding)
   int    4   : 0000 0000 0000 0000 0000 0000 0000 0100

 reinterpret_cast<uintptr_t>(ptr) → the BITS are copied as they are, only the TYPE changes
   Data*     : 0000 ... 0001 0110 1111 0010 0111 1110 1000 1111 0000   (= 0x16f27e8f0)
   uintptr_t : 0000 ... 0001 0110 1111 0010 0111 1110 1000 1111 0000   (= 6159853808)
```
`0x16f27e8f0` (hexadecimal) and `6159853808` (decimal) are **the same number** written in two bases. That's exactly what the program prints:
```
Original address:      0x16f27e8f0     ← std::cout prints a pointer in hex
Serialized (uintptr_t): 6159853808     ← and an integer in decimal
Deserialized address:  0x16f27e8f0     ← back to a pointer: identical
```

#### 4.3 Why only `reinterpret_cast` can do this
A pointer and an integer are **unrelated types**. There's no "value conversion" between them, so `static_cast` refuses:
```cpp
uintptr_t a = static_cast<uintptr_t>(ptr);       // ❌ compile error: invalid static_cast
uintptr_t b = reinterpret_cast<uintptr_t>(ptr);  // ✅
Data*     p = reinterpret_cast<Data*>(b);        // ✅ and back again
```
`reinterpret_cast` is used for low-level work: pointer ↔ integer, or pointer to one type ↔ pointer to an unrelated type. **The compiler checks nothing**, so you're responsible for making sure the result makes sense.

#### 4.4 Why `uintptr_t` and not `int` or `long`?
The integer must be **big enough to hold every bit of an address**. Otherwise part of the address is cut off and the pointer you get back points somewhere else:

```
 Data* ptr            = 0x0000 0001 6F27 E8F0   (64 bits)
 int   (32 bits)      =             6F27 E8F0   ← the top half is LOST ❌
 back to Data*        = 0x0000 0000 6F27 E8F0   ← wrong address → crash / undefined behaviour
 uintptr_t (64 bits)  = 0x0000 0001 6F27 E8F0   ← everything kept ✅
```

| Type | Size on a 64-bit Mac / Linux | Can always hold a pointer? |
| :--- | :--- | :--- |
| `int` | 32 bits | ❌ too small |
| `long` | 64 bits | ⚠️ not guaranteed (64-bit Windows: `long` is 32 bits) |
| `uintptr_t` | **as big as a pointer**, on every system | ✅ **this is its whole purpose** |

**`uintptr_t`** = **u**nsigned **int**eger big enough to hold a **p**oin**t**e**r**. The standard guarantees:
> converting a valid pointer to `uintptr_t` and back to the same pointer type gives a pointer **equal to the original**.

Which is exactly what ex01 tests with `if (back == &data)`.

- It's **unsigned** because addresses are never negative. (The signed version is `intptr_t`.)
- It comes from **`<stdint.h>`**. The C++ header `<cstdint>` only exists since C++11, and we compile with `-std=c++98`.

#### 4.5 What ex01 actually does
```cpp
Data data;                                         // 1. a real object, here on the stack
data.id = 42; data.name = "Marvin"; data.value = 4.2;

uintptr_t raw  = Serializer::serialize(&data);     // 2. address  → number
Data*     back = Serializer::deserialize(raw);     // 3. number   → address

back == &data      // true: the same address
back->name         // "Marvin": we reach the ORIGINAL object through it
```
```
  data ┌─────────────────┐ ◄──── &data  ─┐
       │ id    = 42      │               │ serialize   ┌──────────────────┐
       │ name  = Marvin  │               └───────────► │ raw = 6159853808 │
       │ value = 4.2     │               ┌──────────── └──────────────────┘
       └─────────────────┘ ◄──── back ───┘ deserialize
```
**Serialization** in general means turning something into a form that can be stored or sent (bytes, text, a number…), and **deserialization** turns it back.

⚠️ Here **only the address** is serialized, **not the data itself**:
- `raw` is only meaningful **inside this running program**. Saved to a file and read by another program, or by the same program later, it would point to nothing.
- If `data` is destroyed, `back` becomes a **dangling pointer**, even though `raw` still "looks fine".
- The struct isn't copied: changing `back->id` changes `data.id`, because they're the same object.

💡 **Evaluation questions:**
- *Why `reinterpret_cast`?* Pointer and integer are unrelated types. Only `reinterpret_cast` converts between them, and it does so without changing the bits.
- *Why `uintptr_t`?* It's guaranteed to be large enough to hold a pointer, so the round-trip gives back exactly the same address. `int` could cut it.
- *Is the `Data` copied?* No. Only its address goes through the integer.

### 5. `dynamic_cast` (ex02)
A **safe downcast**, checked **at run time** using RTTI (Run-Time Type Information):
```mermaid
classDiagram
    Base <|-- A
    Base <|-- B
    Base <|-- C
    class Base {
        +~Base() virtual
    }
```
```cpp
Base* p = generate();                 // really an A, B or C, but which one?

A* a = dynamic_cast<A*>(p);           // pointer version
if (a != NULL) { /* it's an A */ }    // NULL if p isn't really an A

try {
    A& r = dynamic_cast<A&>(*p);      // reference version
} catch (std::exception&) {           // throws std::bad_cast if it isn't an A
}
```
- It **only works on polymorphic classes**, meaning classes with at least one `virtual` function. That's why `Base` has a virtual destructor: RTTI is stored next to the vtable.
- It costs a little at run time, which `static_cast` doesn't.

| Downcast `Base*` → `A*` | object really is an `A` | object is really a `B` |
| :--- | :--- | :--- |
| `static_cast` | ✅ works | ❌ wrong pointer, undefined behaviour |
| `dynamic_cast` (pointer) | ✅ works | returns `NULL` |
| `dynamic_cast` (reference) | ✅ works | throws `std::bad_cast` |

### 6. `const_cast`
The only cast that can add or remove `const`:
```cpp
void legacy(char* s);                  // an old C function that doesn't modify s
const char* msg = "hi";
legacy(const_cast<char*>(msg));        // OK only if legacy really doesn't write to it
```
Writing to an object that was **originally** declared `const` is still undefined behaviour.

### 7. Upcast vs. downcast
```
        Base          ▲ upcast (A* → Base*): always safe, happens implicitly
         │            │
         A            ▼ downcast (Base* → A*): may be wrong → use dynamic_cast
```

### 8. Special floating-point values (ex00)
`float` and `double` follow the IEEE 754 standard, which has special values:
| Value | Meaning | How to get it | Property |
| :--- | :--- | :--- | :--- |
| `+inf` / `-inf` | infinity | `1.0 / 0.0`, overflow | larger / smaller than every other number |
| `nan` | "Not a Number" | `0.0 / 0.0`, `sqrt(-1)` | **`nan != nan`** is true |

That's why `char` and `int` print **impossible** for them: there's no integer that can represent infinity or NaN.

---

## 🚀 How to Compile & Run

Each exercise has its own **Makefile** (`all`, `clean`, `fclean`, `re`).

```bash
cd cpp06/ex00 && make && ./convert 42
cd cpp06/ex01 && make && ./serializer
cd cpp06/ex02 && make && ./identify
```

---

<div align="center">

<table>
  <tr>
    <td align="left" width="33%"><a href="../cpp05/README.md">⬅ cpp05</a></td>
    <td align="center" width="33%"><a href="../README.md">🏠 All modules</a></td>
    <td align="right" width="33%"><a href="../cpp07/README.md">cpp07 ➡</a></td>
  </tr>
</table>

<sub>Made with ☕ at <b>42 Abu Dhabi</b></sub>

</div>
