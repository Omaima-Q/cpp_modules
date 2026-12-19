# CPP Module 00 - Namespaces, classes, member functions, stdio streams

This is the first step from C to C++: replacing `printf` / `char *` with
`std::cout` / `std::string`, and grouping data together with the functions
that act on it inside **classes**.

## 📂 Projects Overview

| Cpp00 | Name | Description | Key Concepts |
| :--- | :--- | :--- | :--- |
| **ex00** | Megaphone | Prints its arguments in uppercase | `std::cout`, `std::string`, `std::toupper` |
| **ex01** | My Awesome PhoneBook | Interactive phonebook holding up to 8 contacts | Classes, `private` / `public`, getters / setters, `std::getline`, `std::setw` |
| **ex02** | The Job Of Your Dreams | Rebuild the missing `Account.cpp` from a header and a log file | `static` members, timestamps |

All exercises compile with `c++ -Wall -Wextra -Werror -std=c++98`.

---

## ex00 - Megaphone

- Prints every argument in uppercase, separated by spaces.
- With no arguments it prints `* LOUD AND UNBEARABLE FEEDBACK NOISE *`.

```bash
$ ./megaphone "shhhhh... I think the students are asleep..."
SHHHHH... I THINK THE STUDENTS ARE ASLEEP...
```

---

## ex01 - My Awesome PhoneBook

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

## ex02 - The Job Of Your Dreams

We're given `Account.hpp`, `tests.cpp` and a log file, and must write
`Account.cpp` so the program prints the same log (only the timestamps differ).

- **`static` members** (`_nbAccounts`, `_totalAmount`, `_totalNbDeposits`, `_totalNbWithdrawals`) are **shared by every account**. They describe the bank as a whole, while normal members describe one account.
- `static` member functions (`getNbAccounts()`, `displayAccountsInfos()`…) are called on the class itself: `Account::displayAccountsInfos()`.
- `_displayTimestamp()` prints `[YYYYMMDD_HHMMSS]` using `std::time`, `std::localtime`, `std::setw(2)` and `std::setfill('0')`.
- `makeWithdrawal` prints `refused` and returns `false` when the balance would go negative.

---

### 🚀 How to Compile & Run

```bash
cd cpp00/ex00 && make && ./megaphone hello world
cd cpp00/ex01 && make && ./phonebook
cd cpp00/ex02 && make && ./bank
```
