# CPP Module 03 - Inheritance

This module is about **inheritance**: a base robot, `ClapTrap`, and two derived
robots, `ScavTrap` and `FragTrap`, that reuse its code and change some of it.

## 📂 Projects Overview

| Cpp03 | Name | Description | Key Concepts |
| :--- | :--- | :--- | :--- |
| **ex00** | Aaaaand... OPEN! | `ClapTrap`: attack, take damage, repair | Orthodox Canonical Form, game rules with `unsigned int` |
| **ex01** | Serena, my love! | `ScavTrap` inherits from `ClapTrap` | Inheritance, `protected`, construction / destruction order, `virtual` |
| **ex02** | Repetitive work | `FragTrap` inherits from `ClapTrap` | Reusing the same pattern, inherited methods |

All exercises compile with `c++ -Wall -Wextra -Werror -std=c++98`.

---

## ex00 - Aaaaand... OPEN!

| Stat | ClapTrap |
| :--- | :--- |
| Hit points | 10 |
| Energy points | 10 |
| Attack damage | 0 |

- `attack(target)` and `beRepaired(amount)` each **cost 1 energy point**.
- A ClapTrap with **0 hit points or 0 energy points can't do anything**, and says why.
- `takeDamage(amount)` stops at 0 instead of wrapping around. With `unsigned int`, `5 - 10` would become a huge number, so it checks `if (amount >= _hitPoints) _hitPoints = 0;`.

## ex01 - Serena, my love!

`class ScavTrap : public ClapTrap`
- In `ClapTrap`, the attributes move from `private` to **`protected`**, so derived classes can set them.
- **Construction order:** `ClapTrap` constructor → `ScavTrap` constructor.
  **Destruction order:** the reverse, `ScavTrap` destructor → `ClapTrap` destructor.
- `attack()` is overridden with a ScavTrap-specific message, and `guardGate()` is new.
- `ClapTrap`'s destructor and `attack()` are **`virtual`**. Through a `ClapTrap*` pointing to a `ScavTrap`, the ScavTrap version of `attack()` runs, and `delete` runs both destructors.

## ex02 - Repetitive work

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

### 🚀 How to Compile & Run

```bash
cd cpp03/ex00 && make && ./claptrap
cd cpp03/ex01 && make && ./claptrap
cd cpp03/ex02 && make && ./claptrap
```
