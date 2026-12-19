<div align="center">

<sub><a href="../README.md">⬅ Back to all modules</a></sub>

# 🐾 CPP Module 04

### Subtype polymorphism, abstract classes, interfaces

<p>
  <img src="https://img.shields.io/badge/module-04-2ea44f?style=for-the-badge" alt="module 04"/>
  <img src="https://img.shields.io/badge/C%2B%2B-98-00599C?style=for-the-badge" alt="C++ 98"/>
  <img src="https://img.shields.io/badge/exercises-3-555555?style=for-the-badge" alt="exercises 3"/>
  <img src="https://img.shields.io/badge/status-complete-2ea44f?style=for-the-badge" alt="status complete"/>
</p>

<p>
  <img src="https://img.shields.io/badge/-virtual-2ea44f?style=flat-square" alt="virtual"/> <img src="https://img.shields.io/badge/-deep%20copy-2ea44f?style=flat-square" alt="deep copy"/> <img src="https://img.shields.io/badge/-abstract%20class-2ea44f?style=flat-square" alt="abstract class"/>
</p>

</div>

> This module covers **runtime polymorphism**: calling the right function through
> a base-class pointer. It also covers **deep copies** of objects that own memory,
> and **abstract classes**.

<div align="center">

**[📂 Exercises](#-exercises-at-a-glance)** &nbsp;•&nbsp; **[📘 Concepts](#-concepts-explained)** &nbsp;•&nbsp; **[🚀 Compile & Run](#-how-to-compile--run)**

</div>

---

## 📂 Exercises at a Glance

| Exercise | Name | Description | Key Concepts |
| :--- | :--- | :--- | :--- |
| **ex00** | Polymorphism | `Dog` and `Cat` make their own sound through an `Animal*` | `virtual` functions, `WrongAnimal` counter-example |
| **ex01** | I don't want to set the world on fire | Each `Dog` / `Cat` owns a `Brain` on the heap | Deep copy, ownership, virtual destructor |
| **ex02** | Abstract class | `Animal` becomes `AAnimal` and can't be instantiated | Pure virtual functions, abstract classes |

All exercises compile with `c++ -Wall -Wextra -Werror -std=c++98`.

---

## 🔹 ex00 · Polymorphism

```cpp
const Animal* j = new Dog();
j->makeSound();     // "Woof! Woof!"  → Dog::makeSound runs
```
- `Animal::makeSound()` is **`virtual`**, so the function is chosen **at run time** from the real object, not from the pointer type.
- `Animal`'s destructor is **`virtual`**, so `delete` through an `Animal*` also runs the `Dog` / `Cat` destructor.
- **`WrongAnimal` / `WrongCat`** are the counter-example: `makeSound()` is **not** virtual. Through a `WrongAnimal*`, a `WrongCat` makes the **WrongAnimal** sound. `WrongCat::makeSound` *hides* the base version instead of *overriding* it.

## 🔹 ex01 · I don't want to set the world on fire

- `Brain` holds `std::string ideas[100]`.
- `Dog` and `Cat` each **own** a `Brain*`: created with `new` in the constructor and freed with `delete` in the destructor.
- **Deep copy:**
  ```cpp
  Dog::Dog(const Dog& other) : Animal(other), brain(new Brain(*other.brain)) {}
  Dog& Dog::operator=(const Dog& other) { ... *brain = *other.brain; ... }
  ```
  A *shallow* copy would copy only the pointer, so two dogs would share one brain and it would be deleted twice. With a deep copy, each dog gets **its own brain** containing the same ideas.
- The test fills an array with half Dogs and half Cats, then deletes them all **through `Animal*`**. That only works without leaks because the destructor is virtual.

## 🔹 ex02 · Abstract class

```cpp
virtual void makeSound() const = 0;   // pure virtual
```
- One **pure virtual** function makes `AAnimal` **abstract**: `new AAnimal()` no longer compiles.
- Pointers and references to `AAnimal` still work. That's how polymorphism is used.
- Derived classes **must** implement `makeSound()`, otherwise they're abstract too.

`main.cpp` runs 7 tests: the subject's main, an array of animals, deep copy with
the copy constructor, deep copy with assignment (including self-assignment), `Brain` on its own
(index bounds), the abstract-class check, and the Wrong classes.

---

## 📘 Concepts explained

### 1. What is polymorphism?
**Poly** = many, **morph** = forms. **One interface, many behaviours.**
You write code against the base class (`Animal`), and each real object (`Dog`, `Cat`) responds in its own way.

```cpp
const Animal* zoo[3] = { new Dog(), new Cat(), new Dog() };
for (int i = 0; i < 3; i++)
    zoo[i]->makeSound();       // Woof! Woof!   Meow~   Woof! Woof!
```
The loop doesn't know or care which animal it holds. Adding a `Cow` later doesn't change this loop.

C++ has two kinds:
| | Ad-hoc / static (cpp02) | Subtype / dynamic (cpp04) |
| :--- | :--- | :--- |
| How | function & operator **overloading** | `virtual` functions + inheritance |
| Decided | at **compile time** | at **run time** |
| Example | `Fixed(int)` vs `Fixed(float)` | `animal->makeSound()` |

### 2. The class hierarchy

```mermaid
classDiagram
    Animal <|-- Dog
    Animal <|-- Cat
    Dog *-- Brain : owns
    Cat *-- Brain : owns
    WrongAnimal <|-- WrongCat
    class Animal {
        #string type
        +getType() string
        +makeSound() virtual
        +~Animal() virtual
    }
    class Dog {
        -Brain* brain
        +makeSound()
    }
    class Cat {
        -Brain* brain
        +makeSound()
    }
    class Brain {
        -string ideas[100]
    }
    class WrongAnimal {
        +makeSound()  NOT virtual
    }
    class WrongCat {
        +makeSound()  hides
    }
```

### 3. How `virtual` works: the vtable
When a class has a `virtual` function, the compiler gives it a **virtual table** (vtable): a hidden array of function pointers.
Each object stores a hidden pointer (the **vptr**) to its class's vtable. Calling a virtual function means following that pointer.

```
 Animal* a = new Cat();

  a ──►┌────────────────┐        Cat's vtable
       │ vptr ──────────┼──────► ┌─────────────────────────────┐
       │ type = "Cat"   │        │ makeSound  → Cat::makeSound │
       │ brain ─────────┼──┐     │ destructor → Cat::~Cat      │
       └────────────────┘  │     └─────────────────────────────┘
                           ▼
                     ┌───────────┐
                     │ Brain     │  (on the heap)
                     └───────────┘

 a->makeSound();   →  a->vptr->makeSound()  →  Cat::makeSound()  ✅
```
For a **non-virtual** function there's no lookup: the compiler sees `WrongAnimal*` and calls `WrongAnimal::makeSound()` directly.

### 4. Overriding vs. hiding (`Animal` vs. `WrongAnimal`)
```cpp
const WrongAnimal* w = new WrongCat();
w->makeSound();          // "* wrong generic animal noise *", not the cat sound ❌
```
`WrongCat::makeSound()` has the same name, but because the base version isn't `virtual`, it only **hides** the base version. It's used when you call it on a `WrongCat` directly, never through a `WrongAnimal*`.

### 5. Why the destructor must be virtual
```cpp
Animal* a = new Dog();
delete a;
```
| `~Animal()` is… | What runs | Result |
| :--- | :--- | :--- |
| `virtual` | `~Dog()` → `~Animal()` | ✅ Brain deleted, no leak |
| not virtual | `~Animal()` only | ❌ `~Dog()` never runs → Brain leaks (undefined behaviour) |

### 6. Shallow copy vs. deep copy
A `Dog` owns a `Brain*`. The copy the compiler generates would copy **the pointer**, not the brain:

```
 SHALLOW (default, ❌)                    DEEP (ours, ✅)
 ┌────────┐                               ┌────────┐      ┌─────────┐
 │ dog1   │──┐                            │ dog1   │────► │ Brain A │
 └────────┘  │    ┌─────────┐             └────────┘      └─────────┘
             ├──► │ Brain   │
 ┌────────┐  │    └─────────┘             ┌────────┐      ┌─────────┐
 │ dog2   │──┘                            │ dog2   │────► │ Brain B │ (copy of A's ideas)
 └────────┘                               └────────┘      └─────────┘
 • change dog2's idea → dog1 changes too    • fully independent
 • both destructors delete it → double free • each deletes its own Brain
```
```cpp
Dog::Dog(const Dog& other)
    : Animal(other), brain(new Brain(*other.brain)) {}   // a NEW brain, copied from the other one

Dog& Dog::operator=(const Dog& other) {
    if (this != &other) {
        Animal::operator=(other);
        *brain = *other.brain;      // copy the CONTENTS into our existing brain
    }
    return *this;
}
```
> **Rule of Three:** if a class needs a custom destructor (because it owns a resource), it almost certainly needs a custom copy constructor and copy assignment operator too.

### 7. Abstract classes and pure virtual functions
```cpp
class AAnimal {
public:
    virtual void makeSound() const = 0;   // "= 0" → pure virtual: no implementation
};
AAnimal a;                 // ❌ compile error: abstract class
AAnimal* p = new Dog();    // ✅ pointers and references are fine
```
- A class with **at least one** pure virtual function is **abstract**, so it can't be instantiated.
- It describes *what* every animal can do, without saying *how*. That makes sense, because there's no such thing as a "generic animal sound".
- A derived class that doesn't implement every pure virtual function stays abstract.

### 8. Interfaces
C++98 has no `interface` keyword. An **interface** is a class with **only** pure virtual functions (plus a virtual destructor):
```cpp
class ICharacter {
public:
    virtual ~ICharacter() {}
    virtual std::string const& getName() const = 0;
    virtual void use(int idx, ICharacter& target) = 0;
};
```
It's a pure **contract**: "anything that is an `ICharacter` provides these functions." (This is cpp04's ex03, which isn't in this repo.)

---

### 💡 `virtual` in one table

| | `virtual` method | non-`virtual` method |
| :--- | :--- | :--- |
| Chosen by | the **real object type** (run time) | the **pointer type** (compile time) |
| Example | `Animal* a = new Cat; a->makeSound();` → **Cat** sound | `WrongAnimal* w = new WrongCat; w->makeSound();` → **WrongAnimal** sound |

---

## 🚀 How to Compile & Run

```bash
cd cpp04/ex00 && make && ./animals
cd cpp04/ex01 && make && ./animals
cd cpp04/ex02 && make && ./animals
```

---

<div align="center">

<table>
  <tr>
    <td align="left" width="33%"><a href="../cpp03/README.md">⬅ cpp03</a></td>
    <td align="center" width="33%"><a href="../README.md">🏠 All modules</a></td>
    <td align="right" width="33%"><a href="../cpp05/README.md">cpp05 ➡</a></td>
  </tr>
</table>

<sub>Made with ☕ at <b>42 Abu Dhabi</b></sub>

</div>
