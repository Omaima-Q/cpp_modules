#include "Intern.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

/* ---------- canonical form (nothing to copy: the intern has no state) ---------- */

Intern::Intern()
{
}

Intern::Intern(const Intern &other)
{
	(void)other;
}

Intern &Intern::operator=(const Intern &other)
{
	(void)other;
	return *this;
}

Intern::~Intern()
{
}

/* ---------- one small factory per form ---------- */

AForm *Intern::makeShrubbery(const std::string &target) const
{
	return new ShrubberyCreationForm(target);
}

AForm *Intern::makeRobotomy(const std::string &target) const
{
	return new RobotomyRequestForm(target);
}

AForm *Intern::makePardon(const std::string &target) const
{
	return new PresidentialPardonForm(target);
}

/* ---------- makeForm ---------- */

AForm *Intern::makeForm(const std::string &formName, const std::string &target) const
{
	static const std::string	names[3] = {
		"shrubbery creation",
		"robotomy request",
		"presidential pardon"
	};
	// Array of pointers to member functions of Intern.
	static AForm *(Intern::*const makers[3])(const std::string &) const = {
		&Intern::makeShrubbery,
		&Intern::makeRobotomy,
		&Intern::makePardon
	};

	for (int i = 0; i < 3; i++)
	{
		if (names[i] == formName)
		{
			AForm *form = (this->*makers[i])(target);
			std::cout << "Intern creates " << form->getName() << std::endl;
			return form;
		}
	}
	std::cout << "Intern can't create \"" << formName
		<< "\": unknown form name" << std::endl;
	return NULL;
}
