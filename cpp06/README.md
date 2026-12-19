# CPP Module 06 - C++ Casts

This module covers the **C++ cast operators**. C has a single `(type)value`
cast; C++ splits it into separate casts, each with its own purpose and rules,
so the intent of each conversion is visible in the code and checked by the compiler.

## 📂 Projects Overview

| Cpp06 | Name | Description | Key Concepts |
| :--- | :--- | :--- | :--- |
| **ex00** | Conversion of scalar types | Detect a literal's type and convert it to `char`, `int`, `float` and `double` | `static_cast`, `numeric_limits`, NaN / infinity |
| **ex01** | Serialization | Turn a pointer into an integer and back | `reinterpret_cast`, `uintptr_t` |
| **ex02** | Identify real type | Find the real type of a `Base*` / `Base&` without `typeid` | `dynamic_cast`, polymorphism, `std::bad_cast` |

All three exercises compile with `c++ -Wall -Wextra -Werror -std=c++98`.

---

## ex00 - Conversion of scalar types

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

## ex01 - Serialization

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

## ex02 - Identify real type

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

### 4. `reinterpret_cast` (ex01)
It reads **the same bits** as a completely unrelated type. Nothing is converted or checked:
```
 Data* ptr  = 0x16f27e8f0  ──reinterpret_cast──►  uintptr_t raw = 6159853808
           (same 64 bits, just read as a number instead of an address)
```
```cpp
uintptr_t raw  = reinterpret_cast<uintptr_t>(ptr);
Data*     back = reinterpret_cast<Data*>(raw);   // back == ptr ✅
```
**Serialization** in general means turning an object into a form that can be stored or sent (bytes, text…) and **deserialization** turns it back. Here the "form" is just an integer.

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

### 🚀 How to Compile & Run

Each exercise has its own **Makefile** (`all`, `clean`, `fclean`, `re`).

```bash
cd cpp06/ex00 && make && ./convert 42
cd cpp06/ex01 && make && ./serializer
cd cpp06/ex02 && make && ./identify
```
