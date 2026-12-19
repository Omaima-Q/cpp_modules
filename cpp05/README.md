<div align="center">

<sub><a href="../README.md">⬅ Back to all modules</a></sub>

# 🏛️ CPP Module 05

### Repetition and exceptions

<p>
  <img src="https://img.shields.io/badge/module-05-bf3989?style=for-the-badge" alt="module 05"/>
  <img src="https://img.shields.io/badge/C%2B%2B-98-00599C?style=for-the-badge" alt="C++ 98"/>
  <img src="https://img.shields.io/badge/exercises-4-555555?style=for-the-badge" alt="exercises 4"/>
  <img src="https://img.shields.io/badge/status-complete-2ea44f?style=for-the-badge" alt="status complete"/>
</p>

<p>
  <img src="https://img.shields.io/badge/-exceptions-bf3989?style=flat-square" alt="exceptions"/> <img src="https://img.shields.io/badge/-try%2Fcatch-bf3989?style=flat-square" alt="try/catch"/> <img src="https://img.shields.io/badge/-factory-bf3989?style=flat-square" alt="factory"/>
</p>

</div>

> This module covers **exceptions**: `try` / `catch`, and custom exception classes
> that inherit from `std::exception`. The setting is a bureaucracy where
> bureaucrats sign and execute forms, as long as their grade allows it.

<div align="center">

**[📂 Exercises](#-exercises-at-a-glance)** &nbsp;•&nbsp; **[📘 Concepts](#-concepts-explained)** &nbsp;•&nbsp; **[🚀 Compile & Run](#-how-to-compile--run)**

</div>

---

## 📂 Exercises at a Glance

| Exercise | Name | Description | Key Concepts |
| :--- | :--- | :--- | :--- |
| **ex00** | Mommy, when I grow up, I want to be a bureaucrat! | `Bureaucrat` with a grade from 1 to 150 | Custom exceptions, `throw` / `try` / `catch`, `what()` |
| **ex01** | Form up, maggots! | `Form` that a bureaucrat can sign | Exceptions between classes, `const` members |
| **ex02** | No, you need form 28B, not 28C... | Abstract `AForm` with 3 concrete forms that can be executed | Abstract class, pure virtual, template method |
| **ex03** | At least this beats coffee-making | `Intern` creates forms by name | Factory, pointers to member functions |

All exercises compile with `c++ -Wall -Wextra -Werror -std=c++98`.

---

### 💡 Key Concept: grades
**1 is the highest grade and 150 the lowest.** A *smaller* number means *more* power.
- `incrementGrade()` → 3 becomes **2** (better)
- `decrementGrade()` → 3 becomes **4** (worse)
- Any grade outside `[1, 150]` throws `GradeTooHighException` or `GradeTooLowException`.

---

## 🔹 ex00 · Bureaucrat

- `_name` is **`const`**, set once in the constructor. The default constructor is private, because a nameless bureaucrat makes no sense.
- The exceptions are **nested classes** that inherit from `std::exception` and override:
  ```cpp
  virtual const char* what() const throw();
  ```
- The constructor, `incrementGrade()` and `decrementGrade()` all throw when the grade would go out of range.
- `operator<<` prints `<name>, bureaucrat grade <grade>.`

## 🔹 ex01 · Form

- `Form` has a `const` name, a `bool _signed`, and `const` grades for signing and executing. Invalid grades throw in the constructor.
- `Form::beSigned(bureaucrat)` throws `GradeTooLowException` if the bureaucrat's grade is too low.
- `Bureaucrat::signForm(form)` **catches** that exception and prints either
  `<bureaucrat> signed <form>` or `<bureaucrat> couldn't sign <form> because <reason>`.

## 🔹 ex02 · AForm and the concrete forms

`Form` becomes the **abstract** `AForm`. `execute()` is written **once** in the base class and does the checks:
```cpp
void AForm::execute(const Bureaucrat& executor) const {
    if (!_signed)                            throw FormNotSignedException();
    if (executor.getGrade() > _gradeToExec)  throw GradeTooLowException();
    executeAction();                         // pure virtual, each form does its own thing
}
```
(The *template method* pattern: the base class runs the fixed steps, and subclasses fill in one of them.)

| Form | Sign | Exec | Action |
| :--- | :---: | :---: | :--- |
| `ShrubberyCreationForm` | 145 | 137 | Writes ASCII trees to `<target>_shrubbery` |
| `RobotomyRequestForm` | 72 | 45 | Drilling noises, then **50 %** success / failure (`std::rand`) |
| `PresidentialPardonForm` | 25 | 5 | `<target> has been pardoned by Zaphod Beeblebrox` |

`Bureaucrat::executeForm(form)` catches any exception and prints either
`<bureaucrat> executed <form>` or `<bureaucrat> couldn't execute <form> because <reason>`.

## 🔹 ex03 · Intern

`Intern::makeForm(name, target)` returns a new `AForm*`, or `NULL` with an error message if the name is unknown.
Instead of an if/else chain, it uses two matching tables:
```cpp
names[3]  = { "shrubbery creation", "robotomy request", "presidential pardon" };
makers[3] = { &Intern::makeShrubbery, &Intern::makeRobotomy, &Intern::makePardon };
AForm* form = (this->*makers[i])(target);
```
The caller owns the returned form and must `delete` it.

---

## 📘 Concepts explained

### 1. What problem do exceptions solve?
In C, errors come back as **return values**, and every caller must check them:
```c
if (set_grade(b, 0) == -1) { /* handle */ }   // easy to forget, and it clutters the code
```
Constructors **have no return value**, so how would `Bureaucrat("Bob", 0)` report a bad grade?
**Exceptions** separate *where an error happens* from *where it's handled*.

### 2. `throw`, `try`, `catch`
```cpp
try {
    Bureaucrat b("Bob", 0);          // the constructor throws…
    std::cout << "never printed\n";  // …so the rest of the try block is skipped
}
catch (std::exception& e) {          // …and control jumps here
    std::cout << "Error: " << e.what() << std::endl;
}
```
```mermaid
flowchart TD
    A["try { ... }"] --> B{"exception thrown?"}
    B -- no --> C["rest of try runs"] --> E["continue after catch"]
    B -- yes --> D["skip the rest of try<br/>destroy local objects (stack unwinding)"]
    D --> F{"a matching catch?"}
    F -- yes --> G["run that catch block"] --> E
    F -- no --> H["move up to the caller…<br/>none at all → std::terminate()"]
```

### 3. Stack unwinding
When an exception travels up through several functions, **every local object along the way is destroyed properly**, with its destructor called:
```
 main()          try { ... } catch (...) { ◄──────────────────┐ caught here
   └─ signForm()     Bureaucrat local; ← destructor runs ✔    │
        └─ beSigned()   throw GradeTooLowException(); ────────┘
```
That's why destructors matter so much in C++: they clean up even when an error occurs.

### 4. Custom exceptions derived from `std::exception`
```cpp
class Bureaucrat {
public:
    class GradeTooHighException : public std::exception {   // nested class
    public:
        virtual const char* what() const throw() {           // override what()
            return "grade is too high";
        }
    };
};
throw Bureaucrat::GradeTooHighException();
```
- **Nested class:** the exception belongs to `Bureaucrat` (`Bureaucrat::GradeTooHighException`), so the name says exactly where it comes from.
- **Inheriting from `std::exception`** means one `catch (std::exception& e)` can catch *all* of them, which is polymorphism again.
- **`throw()`** after `what()` is the C++98 way of saying "this function never throws".

```mermaid
classDiagram
    exception <|-- GradeTooHighException
    exception <|-- GradeTooLowException
    exception <|-- FormNotSignedException
    class exception {
        <<std>>
        +what() virtual
    }
```

### 5. Catch by reference
```cpp
catch (std::exception& e)   // ✅ by reference: e.what() calls the DERIVED version
catch (std::exception e)    // ❌ by value: the object is "sliced" to a plain std::exception
```
**Slicing:** copying a derived object into a base-class variable keeps only the base part, so the overridden `what()` is lost.

### 6. Catching inside a member function (`signForm`)
The exception doesn't have to reach `main`. `Bureaucrat::signForm` catches it right away and turns it into a message:
```cpp
void Bureaucrat::signForm(Form& form) {
    try {
        form.beSigned(*this);
        std::cout << _name << " signed " << form.getName() << std::endl;
    }
    catch (std::exception& e) {
        std::cout << _name << " couldn't sign " << form.getName()
                  << " because " << e.what() << std::endl;
    }
}
```

### 7. Template method pattern (ex02)
The base class fixes the **steps** of an algorithm, and subclasses fill in **one step**:
```
 AForm::execute(bureaucrat)           ← written ONCE, in AForm
   1. signed?          else throw
   2. grade high enough? else throw
   3. executeAction()  ← pure virtual: each form implements it
        ├── Shrubbery:   write trees to a file
        ├── Robotomy:    50% success
        └── Pardon:      pardoned by Zaphod
```
The checks can't be forgotten in a new form, because they don't live in the subclasses at all.

### 8. Factory (ex03)
A **factory** creates objects **from data** (here a string), so the caller doesn't need to know the concrete classes:
```cpp
Intern someRandomIntern;
AForm* f = someRandomIntern.makeForm("robotomy request", "Bender");  // returns a RobotomyRequestForm
```
The caller only deals with `AForm*`, and adding a new form only changes the Intern.

---

## 🚀 How to Compile & Run

```bash
cd cpp05/ex00 && make && ./bureaucrat
cd cpp05/ex01 && make && ./form
cd cpp05/ex02 && make && ./form
cd cpp05/ex03 && make && ./intern
```

---

<div align="center">

<table>
  <tr>
    <td align="left" width="33%"><a href="../cpp04/README.md">⬅ cpp04</a></td>
    <td align="center" width="33%"><a href="../README.md">🏠 All modules</a></td>
    <td align="right" width="33%"><a href="../cpp06/README.md">cpp06 ➡</a></td>
  </tr>
</table>

<sub>Made with ☕ at <b>42 Abu Dhabi</b></sub>

</div>
