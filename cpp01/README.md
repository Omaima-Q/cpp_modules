# CPP Module 01 - Memory allocation, pointers to members, references, switch

This module covers **where objects live** (stack vs. heap), `new` / `delete`,
the difference between **pointers and references**, file streams, and
**pointers to member functions**.

## 📂 Projects Overview

| Cpp01 | Name | Description | Key Concepts |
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

## ex00 - BraiiiiiiinnnzzzZ

| Function | Where the Zombie lives | Why |
| :--- | :--- | :--- |
| `randomChump(name)` | **Stack** | It's only used inside the function, so it's destroyed automatically when the function returns. Nothing to free. |
| `newZombie(name)` | **Heap** (`new`) | It's returned to the caller and must outlive the function. The caller is responsible for `delete`. |

The destructor prints a message, so you can see exactly **when** each zombie dies.

## ex01 - Moar brainz!

`zombieHorde(N, name)` allocates **all N zombies in one allocation** with `new Zombie[N]`.
This calls the default constructor N times, then each zombie is named with `setName()`.
The array must be freed with **`delete[]`**, not `delete`.

## ex02 - HI THIS IS BRAIN

It prints the address and value of `string`, of `stringPTR` (a pointer) and of `stringREF` (a reference).
All three addresses are identical: **a reference is just another name for the same object**.

## ex03 - Unnecessary violence

- **`HumanA`** takes a weapon in its constructor and **always** has one, so it stores a **`Weapon&`**. A reference must be set at construction and can never be NULL.
- **`HumanB`** can exist without a weapon, so it stores a **`Weapon*`**, which can be NULL, and `setWeapon()` assigns it later.
- `Weapon::getType()` returns a `const std::string&`. Both humans refer to the weapon rather than copying it, so `club.setType(...)` changes what they attack with.

## ex04 - Sed is for losers

```bash
./replace <filename> <s1> <s2>     # writes <filename>.replace
```
- The whole file is read with `buffer << inputFile.rdbuf()`.
- Text is replaced using only `find`, `substr` and `append`. `std::string::replace` is **forbidden** by the subject.
- Handles errors: wrong number of arguments, empty `s1`, a file that can't be opened or read, and an output file that can't be created.
- **`test.sh`** runs 7 automatic tests: normal replace, back-to-back matches, no match, empty `s1`, missing file, wrong argument count, and empty `s2`.

## ex05 - Harl 2.0

`complain(level)` looks the level up in a small table that pairs each name with a **pointer to a member function**:
```cpp
void (Harl::*action)(void);          // pointer to a Harl member function
(this->*(levels[i].action))();       // call it on this object
```
This avoids a chain of `if / else if`.

## ex06 - Harl filter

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

### 🚀 How to Compile & Run

```bash
cd cpp01/ex00 && make && ./zombie
cd cpp01/ex01 && make && ./horde
cd cpp01/ex02 && make && ./brain
cd cpp01/ex03 && make && ./violence
cd cpp01/ex04 && make && ./replace test.txt zombie GHOST   # or: sh test.sh
cd cpp01/ex05 && make && ./harl
cd cpp01/ex06 && make && ./harlFilter DEBUG
```
