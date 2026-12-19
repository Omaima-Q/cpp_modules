# CPP Module 05 - Repetition and exceptions

This module covers **exceptions**: `try` / `catch`, and custom exception classes
that inherit from `std::exception`. The setting is a bureaucracy where
bureaucrats sign and execute forms, as long as their grade allows it.

## 📂 Projects Overview

| Cpp05 | Name | Description | Key Concepts |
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

## ex00 - Bureaucrat

- `_name` is **`const`**, set once in the constructor. The default constructor is private, because a nameless bureaucrat makes no sense.
- The exceptions are **nested classes** that inherit from `std::exception` and override:
  ```cpp
  virtual const char* what() const throw();
  ```
- The constructor, `incrementGrade()` and `decrementGrade()` all throw when the grade would go out of range.
- `operator<<` prints `<name>, bureaucrat grade <grade>.`

## ex01 - Form

- `Form` has a `const` name, a `bool _signed`, and `const` grades for signing and executing. Invalid grades throw in the constructor.
- `Form::beSigned(bureaucrat)` throws `GradeTooLowException` if the bureaucrat's grade is too low.
- `Bureaucrat::signForm(form)` **catches** that exception and prints either
  `<bureaucrat> signed <form>` or `<bureaucrat> couldn't sign <form> because <reason>`.

## ex02 - AForm and the concrete forms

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

## ex03 - Intern

`Intern::makeForm(name, target)` returns a new `AForm*`, or `NULL` with an error message if the name is unknown.
Instead of an if/else chain, it uses two matching tables:
```cpp
names[3]  = { "shrubbery creation", "robotomy request", "presidential pardon" };
makers[3] = { &Intern::makeShrubbery, &Intern::makeRobotomy, &Intern::makePardon };
AForm* form = (this->*makers[i])(target);
```
The caller owns the returned form and must `delete` it.

---

### 🚀 How to Compile & Run

```bash
cd cpp05/ex00 && make && ./bureaucrat
cd cpp05/ex01 && make && ./form
cd cpp05/ex02 && make && ./form
cd cpp05/ex03 && make && ./intern
```
