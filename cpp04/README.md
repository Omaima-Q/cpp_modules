# CPP Module 04 - Subtype polymorphism, abstract classes, interfaces

This module covers **runtime polymorphism**: calling the right function through
a base-class pointer. It also covers **deep copies** of objects that own memory,
and **abstract classes**.

## 📂 Projects Overview

| Cpp04 | Name | Description | Key Concepts |
| :--- | :--- | :--- | :--- |
| **ex00** | Polymorphism | `Dog` and `Cat` make their own sound through an `Animal*` | `virtual` functions, `WrongAnimal` counter-example |
| **ex01** | I don't want to set the world on fire | Each `Dog` / `Cat` owns a `Brain` on the heap | Deep copy, ownership, virtual destructor |
| **ex02** | Abstract class | `Animal` becomes `AAnimal` and can't be instantiated | Pure virtual functions, abstract classes |

All exercises compile with `c++ -Wall -Wextra -Werror -std=c++98`.

---

## ex00 - Polymorphism

```cpp
const Animal* j = new Dog();
j->makeSound();     // "Woof! Woof!"  → Dog::makeSound runs
```
- `Animal::makeSound()` is **`virtual`**, so the function is chosen **at run time** from the real object, not from the pointer type.
- `Animal`'s destructor is **`virtual`**, so `delete` through an `Animal*` also runs the `Dog` / `Cat` destructor.
- **`WrongAnimal` / `WrongCat`** are the counter-example: `makeSound()` is **not** virtual. Through a `WrongAnimal*`, a `WrongCat` makes the **WrongAnimal** sound. `WrongCat::makeSound` *hides* the base version instead of *overriding* it.

## ex01 - I don't want to set the world on fire

- `Brain` holds `std::string ideas[100]`.
- `Dog` and `Cat` each **own** a `Brain*`: created with `new` in the constructor and freed with `delete` in the destructor.
- **Deep copy:**
  ```cpp
  Dog::Dog(const Dog& other) : Animal(other), brain(new Brain(*other.brain)) {}
  Dog& Dog::operator=(const Dog& other) { ... *brain = *other.brain; ... }
  ```
  A *shallow* copy would copy only the pointer, so two dogs would share one brain and it would be deleted twice. With a deep copy, each dog gets **its own brain** containing the same ideas.
- The test fills an array with half Dogs and half Cats, then deletes them all **through `Animal*`**. That only works without leaks because the destructor is virtual.

## ex02 - Abstract class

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

### 💡 `virtual` in one table

| | `virtual` method | non-`virtual` method |
| :--- | :--- | :--- |
| Chosen by | the **real object type** (run time) | the **pointer type** (compile time) |
| Example | `Animal* a = new Cat; a->makeSound();` → **Cat** sound | `WrongAnimal* w = new WrongCat; w->makeSound();` → **WrongAnimal** sound |

---

### 🚀 How to Compile & Run

```bash
cd cpp04/ex00 && make && ./animals
cd cpp04/ex01 && make && ./animals
cd cpp04/ex02 && make && ./animals
```
