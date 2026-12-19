<div align="center">

<sub><a href="../README.md">⬅ Back to all modules</a></sub>

# 🧠 CPP Module 01

### Memory allocation, pointers to members, references, switch

<p>
  <img src="https://img.shields.io/badge/module-01-8957e5?style=for-the-badge" alt="module 01"/>
  <img src="https://img.shields.io/badge/C%2B%2B-98-00599C?style=for-the-badge" alt="C++ 98"/>
  <img src="https://img.shields.io/badge/exercises-7-555555?style=for-the-badge" alt="exercises 7"/>
  <img src="https://img.shields.io/badge/status-complete-2ea44f?style=for-the-badge" alt="status complete"/>
</p>

<p>
  <img src="https://img.shields.io/badge/-new%2Fdelete-8957e5?style=flat-square" alt="new/delete"/> <img src="https://img.shields.io/badge/-references-8957e5?style=flat-square" alt="references"/> <img src="https://img.shields.io/badge/-fstream-8957e5?style=flat-square" alt="fstream"/>
</p>

</div>

> This module covers **where objects live** (stack vs. heap), `new` / `delete`,
> the difference between **pointers and references**, file streams, and
> **pointers to member functions**.

<div align="center">

**[📂 Exercises](#-exercises-at-a-glance)** &nbsp;•&nbsp; **[📘 Concepts](#-concepts-explained)** &nbsp;•&nbsp; **[🚀 Compile & Run](#-how-to-compile--run)**

</div>

---

## 📂 Exercises at a Glance

| Exercise | Name | Description | Key Concepts |
| :--- | :--- | :--- | :--- |
| **ex00** | BraiiiiiiinnnzzzZ | Create zombies on the stack and on the heap | Stack vs. heap, `new` / `delete`, destructors |
| **ex01** | Moar brainz! | Allocate a horde of N zombies in one go | `new[]` / `delete[]` |
| **ex02** | HI THIS IS BRAIN | Compare a variable, a pointer to it and a reference to it | Pointers vs. references |
| **ex03** | Unnecessary violence | `HumanA` always has a weapon, `HumanB` might not | Reference member vs. pointer member |
| **ex04** | Sed is for losers | Replace every `s1` with `s2` in a file | `std::ifstream` / `std::ofstream`, `find` / `substr` |
| **ex05** | Harl 2.0 | Call the right complaint level without an if/else chain | Pointers to member functions |
| **ex06** | Harl filter | Print the given level and every level above it | `switch` with fall-through |

All exercises compile with `c++ -Wall -Wextra -Werror -std=c++98`.

---

## 🔹 ex00 · BraiiiiiiinnnzzzZ

| Function | Where the Zombie lives | Why |
| :--- | :--- | :--- |
| `randomChump(name)` | **Stack** | It's only used inside the function, so it's destroyed automatically when the function returns. Nothing to free. |
| `newZombie(name)` | **Heap** (`new`) | It's returned to the caller and must outlive the function. The caller is responsible for `delete`. |

The destructor prints a message, so you can see exactly **when** each zombie dies.

## 🔹 ex01 · Moar brainz!

`zombieHorde(N, name)` allocates **all N zombies in one allocation** with `new Zombie[N]`.
This calls the default constructor N times, then each zombie is named with `setName()`.
The array must be freed with **`delete[]`**, not `delete`.

## 🔹 ex02 · HI THIS IS BRAIN

It prints the address and value of `string`, of `stringPTR` (a pointer) and of `stringREF` (a reference).
All three addresses are identical: **a reference is just another name for the same object**.

## 🔹 ex03 · Unnecessary violence

- **`HumanA`** takes a weapon in its constructor and **always** has one, so it stores a **`Weapon&`**. A reference must be set at construction and can never be NULL.
- **`HumanB`** can exist without a weapon, so it stores a **`Weapon*`**, which can be NULL, and `setWeapon()` assigns it later.
- `Weapon::getType()` returns a `const std::string&`. Both humans refer to the weapon rather than copying it, so `club.setType(...)` changes what they attack with.

## 🔹 ex04 · Sed is for losers

```bash
./replace <filename> <s1> <s2>     # writes <filename>.replace
```
- The whole file is read with `buffer << inputFile.rdbuf()`.
- Text is replaced using only `find`, `substr` and `append`. `std::string::replace` is **forbidden** by the subject.
- Handles errors: wrong number of arguments, empty `s1`, a file that can't be opened or read, and an output file that can't be created.
- **`test.sh`** runs 7 automatic tests: normal replace, back-to-back matches, no match, empty `s1`, missing file, wrong argument count, and empty `s2`.

## 🔹 ex05 · Harl 2.0

`complain(level)` looks the level up in a small table that pairs each name with a **pointer to a member function**:
```cpp
void (Harl::*action)(void);          // pointer to a Harl member function
(this->*(levels[i].action))();       // call it on this object
```
This avoids a chain of `if / else if`.

## 🔹 ex06 · Harl filter

The level string becomes a number, which goes into a `switch` with **no `break`** between cases.
Each case **falls through** to the next, so `WARNING` prints WARNING and ERROR.

```bash
$ ./harlFilter WARNING
[ WARNING ]
I think I deserve to have some extra bacon for free. ...
[ ERROR ]
This is unacceptable! I want to speak to the manager now.
```

---

## 📘 Concepts explained

### 1. Stack vs. heap
A program has two main places to keep objects:

```
 High addresses
 ┌──────────────────────────┐
 │          STACK           │  local variables: Zombie zombie("Mary");
 │  (grows down ↓)          │  • created when the function starts
 │                          │  • destroyed AUTOMATICALLY when it returns
 ├──────────────────────────┤
 │            ↓             │
 │                          │
 │            ↑             │
 ├──────────────────────────┤
 │           HEAP           │  new Zombie("Sally")
 │  (grows up ↑)            │  • lives until YOU call delete
 │                          │  • forgetting delete = memory leak
 └──────────────────────────┘
 Low addresses
```

```cpp
void randomChump(std::string name) {
    Zombie zombie(name);          // STACK
    zombie.announce();
}                                 // ← destructor runs automatically here

Zombie* newZombie(std::string name) {
    return new Zombie(name);      // HEAP: survives after the function returns
}
// caller:
Zombie* z = newZombie("Sally");
z->announce();
delete z;                         // ← YOU must do this, or it leaks
```

**How to choose:**
| Use the stack when… | Use the heap when… |
| :--- | :--- |
| the object is only needed inside the current scope | the object must **outlive** the function that creates it |
| the size is known at compile time | the size is only known at run time (e.g. `new Zombie[N]`) |

> ⚠️ Never return a pointer to a stack object. It's destroyed when the function returns, so the pointer **dangles**.

### 2. `new` / `delete` vs. `malloc` / `free`
| | `malloc` / `free` (C) | `new` / `delete` (C++) |
| :--- | :--- | :--- |
| Calls the constructor | ❌ | ✅ |
| Calls the destructor | ❌ | ✅ |
| Returns | `void*` (needs a cast) | the correct pointer type |
| Arrays | `malloc(n * size)` | `new T[n]` … `delete[] p` |

Always **match** them: `new` → `delete`, and `new[]` → `delete[]`. Mixing them is undefined behaviour.

```cpp
Zombie* horde = new Zombie[5];   // 5 constructors are called
delete[] horde;                  // 5 destructors are called (plain delete would only call 1)
```

### 3. References vs. pointers
A **reference** is an **alias**, another name for an object that already exists.
A **pointer** is a variable that **holds an address**.

```cpp
std::string  str = "HI THIS IS BRAIN";
std::string* ptr = &str;    // ptr stores the address of str
std::string& ref = str;     // ref IS str, under another name
```
```
          ┌────────────────────────┐
 str ───► │ "HI THIS IS BRAIN"     │  address 0x7ff...a0
 ref ───► │   (same object)        │
          └────────────────────────┘
                    ▲
 ┌──────────────┐   │
 │ ptr          │───┘   ptr is its own variable, holding 0x7ff...a0
 │ 0x7ff...a0   │
 └──────────────┘
```

| | Pointer `T*` | Reference `T&` |
| :--- | :--- | :--- |
| Can be NULL | ✅ | ❌ always refers to something |
| Can point to something else later | ✅ | ❌ bound once, at creation |
| Must be initialized | ❌ | ✅ |
| Syntax to use it | `ptr->x`, `*ptr` | `ref.x` (like a normal variable) |

**ex03 in one sentence:** `HumanA` *always* has a weapon → **reference**; `HumanB` *might not* have one → **pointer** (NULL = unarmed).

### 4. Initialization lists
A reference member (like `HumanA::_weapon`) or a `const` member **must** be set when the object is built, and assigning it inside the constructor body is too late. The **initialization list** solves this:
```cpp
HumanA::HumanA(std::string name, Weapon& weapon)
    : _name(name), _weapon(weapon)    // ← initialization list: runs BEFORE the body
{
}
```

### 5. File streams
```cpp
#include <fstream>
std::ifstream in("file.txt");          // read
std::ofstream out("file.txt.replace"); // write (creates or overwrites the file)
if (!in.is_open()) { /* error */ }

std::stringstream buffer;
buffer << in.rdbuf();                  // copy the whole file into the buffer
std::string content = buffer.str();
out << content;                        // write it out like std::cout
```
Streams close themselves automatically when they go out of scope, thanks to their destructor.

### 6. Pointers to member functions
A normal function pointer can't point to a member function, because a member function needs an object to run on (`this`).
```cpp
void (Harl::*f)(void) = &Harl::debug;   // f points to Harl's debug method
Harl harl;
(harl.*f)();       // call it on an object
(this->*f)();      // or, inside the class, on the current object
```
That lets us replace a chain of `if`s with a lookup table:
```
 "DEBUG"   ──► &Harl::debug
 "INFO"    ──► &Harl::info
 "WARNING" ──► &Harl::warning
 "ERROR"   ──► &Harl::error
```

### 7. `switch` fall-through
Without `break`, execution **continues into the next case**:
```cpp
switch (level) {
    case 0: debug();     // no break → keeps going
    case 1: info();
    case 2: warning();
    case 3: error(); break;
}
// level = 2  →  warning(), error()
```

---

## 🚀 How to Compile & Run

```bash
cd cpp01/ex00 && make && ./zombie
cd cpp01/ex01 && make && ./horde
cd cpp01/ex02 && make && ./brain
cd cpp01/ex03 && make && ./violence
cd cpp01/ex04 && make && ./replace test.txt zombie GHOST   # or: sh test.sh
cd cpp01/ex05 && make && ./harl
cd cpp01/ex06 && make && ./harlFilter DEBUG
```

---

<div align="center">

<table>
  <tr>
    <td align="left" width="33%"><a href="../cpp00/README.md">⬅ cpp00</a></td>
    <td align="center" width="33%"><a href="../README.md">🏠 All modules</a></td>
    <td align="right" width="33%"><a href="../cpp02/README.md">cpp02 ➡</a></td>
  </tr>
</table>

<sub>Made with ☕ at <b>42 Abu Dhabi</b></sub>

</div>
