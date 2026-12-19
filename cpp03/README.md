<div align="center">

<sub><a href="../README.md">⬅ Back to all modules</a></sub>

# 🤖 CPP Module 03

### Inheritance

<p>
  <img src="https://img.shields.io/badge/module-03-e5534b?style=for-the-badge" alt="module 03"/>
  <img src="https://img.shields.io/badge/C%2B%2B-98-00599C?style=for-the-badge" alt="C++ 98"/>
  <img src="https://img.shields.io/badge/exercises-3-555555?style=for-the-badge" alt="exercises 3"/>
  <img src="https://img.shields.io/badge/status-complete-2ea44f?style=for-the-badge" alt="status complete"/>
</p>

<p>
  <img src="https://img.shields.io/badge/-inheritance-e5534b?style=flat-square" alt="inheritance"/> <img src="https://img.shields.io/badge/-protected-e5534b?style=flat-square" alt="protected"/> <img src="https://img.shields.io/badge/-ctor%2Fdtor%20order-e5534b?style=flat-square" alt="ctor/dtor order"/>
</p>

</div>

> This module is about **inheritance**: a base robot, `ClapTrap`, and two derived
> robots, `ScavTrap` and `FragTrap`, that reuse its code and change some of it.

<div align="center">

**[📂 Exercises](#-exercises-at-a-glance)** &nbsp;•&nbsp; **[📘 Concepts](#-concepts-explained)** &nbsp;•&nbsp; **[🚀 Compile & Run](#-how-to-compile--run)**

</div>

---

## 📂 Exercises at a Glance

| Exercise | Name | Description | Key Concepts |
| :--- | :--- | :--- | :--- |
| **ex00** | Aaaaand... OPEN! | `ClapTrap`: attack, take damage, repair | Orthodox Canonical Form, game rules with `unsigned int` |
| **ex01** | Serena, my love! | `ScavTrap` inherits from `ClapTrap` | Inheritance, `protected`, construction / destruction order, `virtual` |
| **ex02** | Repetitive work | `FragTrap` inherits from `ClapTrap` | Reusing the same pattern, inherited methods |

All exercises compile with `c++ -Wall -Wextra -Werror -std=c++98`.

---

## 🔹 ex00 · Aaaaand... OPEN!

| Stat | ClapTrap |
| :--- | :--- |
| Hit points | 10 |
| Energy points | 10 |
| Attack damage | 0 |

- `attack(target)` and `beRepaired(amount)` each **cost 1 energy point**.
- A ClapTrap with **0 hit points or 0 energy points can't do anything**, and says why.
- `takeDamage(amount)` stops at 0 instead of wrapping around. With `unsigned int`, `5 - 10` would become a huge number, so it checks `if (amount >= _hitPoints) _hitPoints = 0;`.

## 🔹 ex01 · Serena, my love!

`class ScavTrap : public ClapTrap`
- In `ClapTrap`, the attributes move from `private` to **`protected`**, so derived classes can set them.
- **Construction order:** `ClapTrap` constructor → `ScavTrap` constructor.
  **Destruction order:** the reverse, `ScavTrap` destructor → `ClapTrap` destructor.
- `attack()` is overridden with a ScavTrap-specific message, and `guardGate()` is new.
- `ClapTrap`'s destructor and `attack()` are **`virtual`**. Through a `ClapTrap*` pointing to a `ScavTrap`, the ScavTrap version of `attack()` runs, and `delete` runs both destructors.

## 🔹 ex02 · Repetitive work

`class FragTrap : public ClapTrap`: the same structure as ScavTrap, with different stats and `highFivesGuys()`.
FragTrap does **not** override `attack()`. It uses `ClapTrap::attack` with its own damage value.

| Stat | ClapTrap | ScavTrap | FragTrap |
| :--- | :--- | :--- | :--- |
| Hit points | 10 | 100 | 100 |
| Energy points | 10 | 50 | 100 |
| Attack damage | 0 | 20 | 30 |
| Special ability | - | `guardGate()` | `highFivesGuys()` |

`main.cpp` runs 15 labelled tests: running out of energy, lethal damage, copies,
construction / destruction chaining, and polymorphism through a `ClapTrap*`.

---

## 📘 Concepts explained

### 1. Inheritance: an "is-a" relationship
A derived class **reuses** everything from its base class and can **add** or **change** behaviour.
"A ScavTrap **is a** ClapTrap, with more HP and a `guardGate()` ability."

```mermaid
classDiagram
    ClapTrap <|-- ScavTrap
    ClapTrap <|-- FragTrap
    class ClapTrap {
        #string _name
        #unsigned _hitPoints
        #unsigned _energyPoints
        #unsigned _attackDamage
        +attack(target) virtual
        +takeDamage(amount)
        +beRepaired(amount)
    }
    class ScavTrap {
        +attack(target)  overrides
        +guardGate()
    }
    class FragTrap {
        +highFivesGuys()
    }
```
(`#` = protected, `+` = public)

```cpp
class ScavTrap : public ClapTrap { ... };   // ScavTrap inherits from ClapTrap

ScavTrap s("Serena");
s.takeDamage(10);    // inherited from ClapTrap, no code written in ScavTrap
s.guardGate();       // added by ScavTrap
```

### 2. `protected`: the access level in between
| Member is… | The class itself | Derived classes | Outside code |
| :--- | :---: | :---: | :---: |
| `public` | ✅ | ✅ | ✅ |
| `protected` | ✅ | ✅ | ❌ |
| `private` | ✅ | ❌ | ❌ |

In ex00 the attributes are `private`. From ex01 they become `protected`, so `ScavTrap`'s constructor can write `_hitPoints = 100;`.

### 3. Construction and destruction order
An object is built **from the base upward** and destroyed **in exactly the reverse order**, like stacking and unstacking boxes:

```
 ScavTrap s("Serena");                    } // end of scope
 ────────────────────────                 ────────────────────────
 1. ClapTrap constructor  ┐               1. ScavTrap destructor  ┐
 2. ScavTrap constructor  ▼               2. ClapTrap destructor  ▼
```
```cpp
ScavTrap::ScavTrap(const std::string& name) : ClapTrap(name)   // ← the base is built first
{
    _hitPoints = 100;      // then ScavTrap adjusts the values
    _energyPoints = 50;
    _attackDamage = 20;
}
```
Why this order? The derived part is built **on top of** the base part. It must not exist before its foundation, and the foundation must not be removed while something still sits on it.

### 4. Overriding vs. overloading
| | Overriding | Overloading |
| :--- | :--- | :--- |
| Where | base class **and** derived class | same scope |
| Signature | **identical** | **different** parameters |
| Example | `ScavTrap::attack(const std::string&)` replaces `ClapTrap::attack(const std::string&)` | `Fixed(int)` and `Fixed(float)` |

### 5. `virtual` and the virtual destructor
Without `virtual`, the function that runs depends on the **pointer type**. With `virtual`, it depends on the **real object**:
```cpp
ClapTrap* p = new ScavTrap("PolyBot");
p->attack("x");   // attack is virtual → ScavTrap::attack runs ✅
delete p;         // destructor is virtual → ~ScavTrap() then ~ClapTrap() ✅
```
If the destructor **weren't** virtual, `delete p` would only call `~ClapTrap()`. The ScavTrap part would never be destroyed, which is undefined behaviour. **Rule:** a class meant to be inherited from needs a virtual destructor. (cpp04 covers this in depth.)

### 6. Reusing the base class's code
A derived class can call the base version explicitly with `Base::`:
```cpp
ScavTrap& ScavTrap::operator=(const ScavTrap& other) {
    if (this != &other)
        ClapTrap::operator=(other);   // let ClapTrap copy its own attributes
    return *this;
}
ScavTrap::ScavTrap(const ScavTrap& other) : ClapTrap(other) {}   // same for copying
```

### 7. The diamond problem (bonus ex03, not in this repo)
If a `DiamondTrap` inherited from **both** ScavTrap and FragTrap, it would contain **two** ClapTrap parts:
```
          ClapTrap
          /      \
    ScavTrap    FragTrap
          \      /
        DiamondTrap      ← two copies of _name, _hitPoints… which one?
```
`virtual` inheritance (`class ScavTrap : virtual public ClapTrap`) solves this by sharing a single ClapTrap.

---

## 🚀 How to Compile & Run

```bash
cd cpp03/ex00 && make && ./claptrap
cd cpp03/ex01 && make && ./claptrap
cd cpp03/ex02 && make && ./claptrap
```

---

<div align="center">

<table>
  <tr>
    <td align="left" width="33%"><a href="../cpp02/README.md">⬅ cpp02</a></td>
    <td align="center" width="33%"><a href="../README.md">🏠 All modules</a></td>
    <td align="right" width="33%"><a href="../cpp04/README.md">cpp04 ➡</a></td>
  </tr>
</table>

<sub>Made with ☕ at <b>42 Abu Dhabi</b></sub>

</div>
