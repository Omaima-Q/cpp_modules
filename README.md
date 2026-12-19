# CPP Modules - 42 Abu Dhabi

This repository contains my solutions for the C++ modules at 42 Abu Dhabi.
The goal of these exercises is to move from **procedural programming (C)** to
**object-oriented programming (C++)**, one concept at a time.

Every module has its own README, which explains each exercise and the C++ concepts
behind it, with examples and diagrams. 👉 Click a module name below.

## 📂 Modules Overview

| Module | Topic | Exercises | Key Concepts |
| :--- | :--- | :--- | :--- |
| [**cpp00**](cpp00/README.md) | Namespaces, classes, member functions, stdio streams | Megaphone · PhoneBook · Account | `std::cout`, `std::string`, classes, `public` / `private`, `static` members |
| [**cpp01**](cpp01/README.md) | Memory allocation, references, pointers to members, switch | Zombies · Brain · Weapons · Replace · Harl | Stack vs. heap, `new` / `delete`, references vs. pointers, file streams |
| [**cpp02**](cpp02/README.md) | Ad-hoc polymorphism, operator overloading, Orthodox Canonical Form | Fixed-point class · BSP | Canonical form, operator overloading, fixed-point numbers |
| [**cpp03**](cpp03/README.md) | Inheritance | ClapTrap · ScavTrap · FragTrap | Inheritance, `protected`, construction / destruction order |
| [**cpp04**](cpp04/README.md) | Subtype polymorphism, abstract classes, interfaces | Animals · Brain · Abstract animal | `virtual`, vtable, deep copy, pure virtual functions |
| [**cpp05**](cpp05/README.md) | Repetition and exceptions | Bureaucrat · Forms · Intern | `try` / `throw` / `catch`, custom exceptions, factory |
| [**cpp06**](cpp06/README.md) | C++ casts | Scalar converter · Serializer · Identify | `static_cast`, `reinterpret_cast`, `dynamic_cast`, `uintptr_t` |

## 🧭 How the concepts build on each other

```mermaid
flowchart LR
    A["cpp00<br/>classes & objects"] --> B["cpp01<br/>memory & references"]
    B --> C["cpp02<br/>canonical form &<br/>operator overloading"]
    C --> D["cpp03<br/>inheritance"]
    D --> E["cpp04<br/>polymorphism &<br/>abstract classes"]
    E --> F["cpp05<br/>exceptions"]
    E --> G["cpp06<br/>casts"]
```

## 📁 Repository Structure

```
cpp_modules/
├── README.md          ← you are here
├── cpp00/
│   ├── README.md      ← explanations for this module
│   ├── ex00/          ← each exercise: sources + Makefile
│   ├── ex01/
│   └── ex02/
├── cpp01/
│   └── ...
└── cpp06/
```

## 🚀 How to Compile & Run

Each exercise has its own **Makefile** with the standard rules:

| Rule | What it does |
| :--- | :--- |
| `make` | compile the program |
| `make clean` | remove object files (`.o`) |
| `make fclean` | remove object files **and** the program |
| `make re` | `fclean` then `make` |

```bash
# Example: the PhoneBook
cd cpp00/ex01
make
./phonebook
```

Everything compiles with `c++ -Wall -Wextra -Werror -std=c++98`.
