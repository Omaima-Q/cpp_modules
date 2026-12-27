<div align="center">

# 🚀 CPP Modules

### From procedural **C** to object-oriented **C++**, one concept at a time

<p>
  <img src="https://img.shields.io/badge/C%2B%2B-98-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++98"/>
  <img src="https://img.shields.io/badge/42-Abu%20Dhabi-000000?style=for-the-badge&logo=42&logoColor=white" alt="42 Abu Dhabi"/>
  <img src="https://img.shields.io/badge/modules-10%20%2F%2010-2ea44f?style=for-the-badge" alt="Modules 10/10"/>
  <img src="https://img.shields.io/badge/flags--Wall%20--Wextra%20--Werror-critical?style=for-the-badge" alt="-Wall -Wextra -Werror"/>
</p>

<sub>My solutions to the C++ piscine modules at <b>42 Abu Dhabi</b>. Every module has its own README with explanations, examples and diagrams.</sub>

</div>

---

## 📚 The Modules

<table>
  <tr>
    <td width="50%" valign="top">

### 🧱 [cpp00](cpp00/README.md)
**Namespaces, classes & streams**

Megaphone · PhoneBook · Account

`std::string` `class` `private` `static`

<sub>👉 [Read the explanations](cpp00/README.md)</sub>

</td>
    <td width="50%" valign="top">

### 🧠 [cpp01](cpp01/README.md)
**Memory, references & pointers to members**

Zombies · Brain · Weapons · Replace · Harl

`new/delete` `stack vs heap` `T&` `fstream`

<sub>👉 [Read the explanations](cpp01/README.md)</sub>

</td>
  </tr>
  <tr>
    <td width="50%" valign="top">

### 🔢 [cpp02](cpp02/README.md)
**Operator overloading & canonical form**

Fixed-point class · BSP

`operator+` `operator<<` `copy ctor` `a++ vs ++a`

<sub>👉 [Read the explanations](cpp02/README.md)</sub>

</td>
    <td width="50%" valign="top">

### 🤖 [cpp03](cpp03/README.md)
**Inheritance**

ClapTrap · ScavTrap · FragTrap

`: public Base` `protected` `ctor/dtor order`

<sub>👉 [Read the explanations](cpp03/README.md)</sub>

</td>
  </tr>
  <tr>
    <td width="50%" valign="top">

### 🐾 [cpp04](cpp04/README.md)
**Polymorphism & abstract classes**

Animals · Brain · Abstract animal

`virtual` `vtable` `deep copy` `= 0`

<sub>👉 [Read the explanations](cpp04/README.md)</sub>

</td>
    <td width="50%" valign="top">

### 🏛️ [cpp05](cpp05/README.md)
**Exceptions**

Bureaucrat · Forms · Intern

`try/catch` `throw` `std::exception` `factory`

<sub>👉 [Read the explanations](cpp05/README.md)</sub>

</td>
  </tr>
  <tr>
    <td width="50%" valign="top">

### 🔄 [cpp06](cpp06/README.md)
**C++ casts**

Scalar converter · Serializer · Identify

`static_cast` `reinterpret_cast` `dynamic_cast`

<sub>👉 [Read the explanations](cpp06/README.md)</sub>

</td>
    <td width="50%" valign="top">

### 🧩 [cpp07](cpp07/README.md)
**Templates**

swap / min / max · Iter · Array

`template` `typename T` `instantiation` `new[]`

<sub>👉 [Read the explanations](cpp07/README.md)</sub>

</td>
  </tr>
  <tr>
    <td width="50%" valign="top">

### 📦 [cpp08](cpp08/README.md)
**Containers, iterators & algorithms**

Easy find · Span · MutantStack

`std::vector` `iterator` `std::sort` `std::stack`

<sub>👉 [Read the explanations](cpp08/README.md)</sub>

</td>
    <td width="50%" valign="top">

### 🏁 [cpp09](cpp09/README.md)
**The STL**

Bitcoin Exchange · RPN · PmergeMe

`std::map` `std::stack` `std::deque` `Ford-Johnson`

<sub>👉 [Read the explanations](cpp09/README.md)</sub>

</td>
  </tr>
</table>

---

## 📈 Progress

| Module | Topic | Status |
| :---: | :--- | :---: |
| **00** | Namespaces, classes, member functions, stdio streams | ✅ |
| **01** | Memory allocation, references, pointers to members, switch | ✅ |
| **02** | Ad-hoc polymorphism, operator overloading, Orthodox Canonical Form | ✅ |
| **03** | Inheritance | ✅ |
| **04** | Subtype polymorphism, abstract classes, interfaces | ✅ |
| **05** | Repetition and exceptions | ✅ |
| **06** | C++ casts | ✅ |
| **07** | Templates | ✅ |
| **08** | Templated containers, iterators, algorithms | ✅ |
| **09** | STL | ✅ |

---

## 🧭 Learning Path

```mermaid
flowchart LR
    A(["🧱 cpp00<br/>classes"]) --> B(["🧠 cpp01<br/>memory"])
    B --> C(["🔢 cpp02<br/>operators"])
    C --> D(["🤖 cpp03<br/>inheritance"])
    D --> E(["🐾 cpp04<br/>polymorphism"])
    E --> F(["🏛️ cpp05<br/>exceptions"])
    E --> G(["🔄 cpp06<br/>casts"])
    F --> H(["🧩 cpp07<br/>templates"])
    G --> H
    H --> I(["📦 cpp08<br/>containers"])
    I --> J(["🏁 cpp09<br/>STL"])
```

---

## ⚡ Quick Start

```bash
git clone https://github.com/Omaima-Q/cpp_modules.git
cd cpp_modules/cpp00/ex01      # pick any module / exercise
make                           # compile
./phonebook                    # run
```

<details>
<summary><b>🛠️ Makefile rules</b> (click to expand)</summary>

<br/>

Every exercise has its own Makefile and compiles with `c++ -Wall -Wextra -Werror -std=c++98`.

| Rule | What it does |
| :--- | :--- |
| `make` | compile the program |
| `make clean` | remove the object files (`.o`) |
| `make fclean` | remove the object files **and** the program |
| `make re` | `fclean`, then `make` |

</details>

<details>
<summary><b>📁 Repository structure</b> (click to expand)</summary>

<br/>

```
cpp_modules/
├── README.md          ← you are here
├── cpp00/
│   ├── README.md      ← explanations, examples & diagrams for this module
│   ├── ex00/          ← each exercise: sources + Makefile
│   ├── ex01/
│   └── ex02/
├── cpp01/
│   └── ...
└── cpp09/
```

</details>

<details>
<summary><b>📏 Rules followed in every module</b> (click to expand)</summary>

<br/>

- ✅ C++98 only: no C++11 features
- ✅ No `using namespace std;` and no `friend`
- ✅ No STL containers or algorithms before cpp08 (apart from the `tests.cpp` provided by the subject in cpp00/ex02)
- ✅ No `printf`, `malloc` or `free`: `std::cout`, `new` and `delete` instead
- ✅ Orthodox Canonical Form for classes from cpp02 onward

</details>

---

<div align="center">

<sub>Made with ☕ and lots of <code>make re</code> at <b>42 Abu Dhabi</b></sub>

⭐ If this helped you understand a concept, feel free to star the repo!

</div>
