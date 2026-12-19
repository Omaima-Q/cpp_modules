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

### 🚀 How to Compile & Run

Each exercise has its own **Makefile** (`all`, `clean`, `fclean`, `re`).

```bash
cd cpp06/ex00 && make && ./convert 42
cd cpp06/ex01 && make && ./serializer
cd cpp06/ex02 && make && ./identify
```
