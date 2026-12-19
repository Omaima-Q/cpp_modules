<div align="center">

<sub><a href="../README.md">⬅ Back to all modules</a></sub>

# 🧱 CPP Module 00

### Namespaces, classes, member functions, stdio streams

<p>
  <img src="https://img.shields.io/badge/module-00-1f6feb?style=for-the-badge" alt="module 00"/>
  <img src="https://img.shields.io/badge/C%2B%2B-98-00599C?style=for-the-badge" alt="C++ 98"/>
  <img src="https://img.shields.io/badge/exercises-3-555555?style=for-the-badge" alt="exercises 3"/>
  <img src="https://img.shields.io/badge/status-complete-2ea44f?style=for-the-badge" alt="status complete"/>
</p>

<p>
  <img src="https://img.shields.io/badge/-classes-1f6feb?style=flat-square" alt="classes"/> <img src="https://img.shields.io/badge/-std%3A%3Astring-1f6feb?style=flat-square" alt="std::string"/> <img src="https://img.shields.io/badge/-static-1f6feb?style=flat-square" alt="static"/>
</p>

</div>

> This is the first step from C to C++: replacing `printf` / `char *` with
> `std::cout` / `std::string`, and grouping data together with the functions
> that act on it inside **classes**.

<div align="center">

**[📂 Exercises](#-exercises-at-a-glance)** &nbsp;•&nbsp; **[📘 Concepts](#-concepts-explained)** &nbsp;•&nbsp; **[🚀 Compile & Run](#-how-to-compile--run)**

</div>

---

## 📂 Exercises at a Glance

| Exercise | Name | Description | Key Concepts |
| :--- | :--- | :--- | :--- |
| **ex00** | Megaphone | Prints its arguments in uppercase | `std::cout`, `std::string`, `std::toupper` |
| **ex01** | My Awesome PhoneBook | Interactive phonebook holding up to 8 contacts | Classes, `private` / `public`, getters / setters, `std::getline`, `std::setw` |
| **ex02** | The Job Of Your Dreams | Rebuild the missing `Account.cpp` from a header and a log file | `static` members, timestamps |

All exercises compile with `c++ -Wall -Wextra -Werror -std=c++98`.

---

## 🔹 ex00 · Megaphone

- Prints every argument in uppercase, separated by spaces.
- With no arguments it prints `* LOUD AND UNBEARABLE FEEDBACK NOISE *`.

```bash
$ ./megaphone "shhhhh... I think the students are asleep..."
SHHHHH... I THINK THE STUDENTS ARE ASLEEP...
```

---

## 🔹 ex01 · My Awesome PhoneBook

Two classes:
- **`Contact`**: first name, last name, nickname, phone number and darkest secret. All fields are **private** and only reachable through setters and `const` getters (encapsulation).
- **`PhoneBook`**: a fixed array `Contact contacts[8]`, with no dynamic allocation.

Commands:
| Command | Behaviour |
| :--- | :--- |
| `ADD` | Asks for each field in turn; an empty field cancels the add. The phone number must be digits only. When the book is full, the **oldest contact is replaced** (`currentIndex = (currentIndex + 1) % 8`). |
| `SEARCH` | Shows a table with 4 columns, each **10 characters wide**, right-aligned with `std::setw(10)`. Longer text is cut to 9 characters plus `.`. Then asks for an index and shows that contact in full. |
| `EXIT` | Quits. **Ctrl-D** (EOF) also exits cleanly. |

---

## 🔹 ex02 · The Job Of Your Dreams

We're given `Account.hpp`, `tests.cpp` and a log file, and must write
`Account.cpp` so the program prints the same log (only the timestamps differ).

- **`static` members** (`_nbAccounts`, `_totalAmount`, `_totalNbDeposits`, `_totalNbWithdrawals`) are **shared by every account**. They describe the bank as a whole, while normal members describe one account.
- `static` member functions (`getNbAccounts()`, `displayAccountsInfos()`…) are called on the class itself: `Account::displayAccountsInfos()`.
- `_displayTimestamp()` prints `[YYYYMMDD_HHMMSS]` using `std::time`, `std::localtime`, `std::setw(2)` and `std::setfill('0')`.
- `makeWithdrawal` prints `refused` and returns `false` when the balance would go negative.

---

## 📘 Concepts explained

### 1. Namespaces and `std::`
A **namespace** groups names together so they don't clash with names from other code.
Everything in the C++ standard library lives in the namespace `std`.

```cpp
namespace bank {
    int total = 0;
}
namespace game {
    int total = 0;      // no clash: this is game::total, the other is bank::total
}

std::cout << bank::total;   // :: is the "scope resolution" operator
```
> `using namespace std;` is **forbidden** in the 42 C++ modules, so we always write `std::` explicitly.

### 2. Streams: `std::cout`, `std::cin`, `std::cerr`
C++ replaces `printf` / `scanf` with **streams**. The `<<` operator *sends* data into a stream, and `>>` *takes* data out of one.

```cpp
int age = 20;
std::cout << "I am " << age << " years old" << std::endl;   // no %d: the type is known
std::cin  >> age;                // reads one word / number
std::getline(std::cin, line);    // reads a whole line (used in the PhoneBook)
std::cerr << "Error!" << std::endl;   // error output
```
| C | C++ |
| :--- | :--- |
| `printf("%d\n", x);` | `std::cout << x << std::endl;` |
| `scanf("%d", &x);` | `std::cin >> x;` |
| `fprintf(stderr, ...)` | `std::cerr << ...` |

Streams are **type-safe**: you can't pass the wrong `%` format, because the compiler picks the right `<<` for each type.

### 💡 Why I used `std::string` instead of `char *`

In this module we move away from C-style `char *` strings to `std::string`. Instead of
handling individual characters by hand, you work with a high-level object that
manages itself. `std::string` keeps the characters **and** the logic for managing them
in a single object. That means **safer memory management**, **easy access to properties**
like `length()`, and a more robust way to handle text through the Standard Library.
It also shows several core OOP principles:

* **Encapsulation:** `std::string` packages the text and its tools (like `.length()`) together.
  The `.at()` method is a built-in safety feature: `s.at(9)` on a 5-letter string detects that the index
  is out of bounds and throws an exception, instead of letting the program behave unpredictably.
* **Automatic memory management:** the object allocates and frees its own memory, which avoids leaks and buffer overflows.
* **Operator overloading:** natural operations like `+` to join strings and `==` to compare them.
* **Safety:** its built-in methods access the content in a controlled way, unlike raw pointers.

```cpp
std::string s = "hello";
s += " world";            // no strcat, no buffer size to worry about
s.length();               // 11
s == "hello world";       // true, no strcmp needed
s.at(42);                 // throws std::out_of_range instead of reading random memory
```

### 3. Classes and objects
A **class** is a blueprint that groups **data** (attributes) and **functions** (member functions / methods) together.
An **object** is one concrete thing built from that blueprint.

```cpp
class Contact {                 // the blueprint
private:
    std::string firstName;      // data
public:
    void setFirstName(std::string s) { firstName = s; }   // behaviour
    std::string getFirstName() const { return firstName; }
};

Contact a;                      // an object (an "instance")
Contact b;                      // another one, with its own firstName
a.setFirstName("Ana");
```

```
   class Contact (blueprint)            objects in memory
  ┌───────────────────────────┐       ┌──────────────────┐   ┌──────────────────┐
  │ - firstName : string      │  ──►  │ a                │   │ b                │
  │ + setFirstName()          │       │ firstName="Ana"  │   │ firstName=""     │
  │ + getFirstName()          │       └──────────────────┘   └──────────────────┘
  └───────────────────────────┘
```

### 4. Encapsulation: `public` vs `private`
| Keyword | Who can access it |
| :--- | :--- |
| `public` | Everyone |
| `private` | Only the class's own member functions |

In the PhoneBook, all contact fields are `private`, so the outside world **must** go through setters and getters.
That way the class controls its own data. For example, `addContact` checks that the phone number contains only digits *before* storing it, and nobody can bypass that check by writing `contact.phoneNumber = ...` directly.

> `struct` and `class` are almost identical in C++. The only difference is that members of a `struct` are `public` by default and members of a `class` are `private` by default.

### 5. Constructor and destructor
- The **constructor** runs automatically when an object is **created**. It has the same name as the class and no return type.
- The **destructor** runs automatically when the object is **destroyed**: at the end of its scope, or on `delete`. It's written `~ClassName()`.

```cpp
PhoneBook::PhoneBook() { currentIndex = 0; totalContacts = 0; }  // ready to use
PhoneBook::~PhoneBook() {}                                       // cleanup goes here

int main() {
    PhoneBook book;      // ← constructor runs here
    ...
}                        // ← destructor runs here (book goes out of scope)
```

### 6. `const` member functions
A `const` after the parameter list promises that the function **won't change the object**.
```cpp
std::string getFirstName() const;   // a getter only reads, so it's const
```
This lets you call it on a `const Contact&`, and the compiler refuses any attempt to modify a member inside it.

### 7. `static` members (ex02)
A normal attribute exists **once per object**. A `static` attribute exists **once for the whole class**, shared by every object.

```
             Account::_nbAccounts = 3          ◄── static: ONE copy, shared
             Account::_totalAmount = 1053
                    ▲      ▲      ▲
   ┌────────────────┴┐ ┌───┴──────────┐ ┌┴───────────────┐
   │ account 0       │ │ account 1    │ │ account 2      │
   │ _amount = 42    │ │ _amount = 54 │ │ _amount = 957  │  ◄── normal: one per object
   └─────────────────┘ └──────────────┘ └────────────────┘
```
```cpp
// Account.cpp: a static attribute must be defined once, outside the class
int Account::_nbAccounts = 0;

Account::Account(int deposit) {
    _accountIndex = _nbAccounts++;   // each new account increases the shared counter
}

Account::displayAccountsInfos();     // a static function is called on the class itself
```
A `static` member function has **no `this`**, so it can only use static members.

---

## 🚀 How to Compile & Run

```bash
cd cpp00/ex00 && make && ./megaphone hello world
cd cpp00/ex01 && make && ./phonebook
cd cpp00/ex02 && make && ./bank
```

---

<div align="center">

<table>
  <tr>
    <td align="left" width="33%">&nbsp;</td>
    <td align="center" width="33%"><a href="../README.md">🏠 All modules</a></td>
    <td align="right" width="33%"><a href="../cpp01/README.md">cpp01 ➡</a></td>
  </tr>
</table>

<sub>Made with ☕ at <b>42 Abu Dhabi</b></sub>

</div>
