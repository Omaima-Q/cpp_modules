#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"
#include <cstdlib>
#include <ctime>

int main(void)
{
	std::srand(std::time(NULL));

	std::cout << "--- 1. print the three forms ---" << std::endl;
	{
		ShrubberyCreationForm s("home");
		RobotomyRequestForm r("Bender");
		PresidentialPardonForm p("Arthur Dent");
		std::cout << s << std::endl << r << std::endl << p << std::endl;
	}

	std::cout << "\n--- 2. execute an unsigned form ---" << std::endl;
	{
		Bureaucrat boss("Boss", 1);
		ShrubberyCreationForm s("home");
		boss.executeForm(s);
	}

	std::cout << "\n--- 3. sign ok, but grade too low to execute ---" << std::endl;
	{
		Bureaucrat clerk("Clerk", 140);	// can sign (145) but not execute (137)
		ShrubberyCreationForm s("home");
		clerk.signForm(s);
		clerk.executeForm(s);
	}

	std::cout << "\n--- 4. shrubbery: full success (creates home_shrubbery) ---" << std::endl;
	{
		Bureaucrat gardener("Gardener", 137);
		ShrubberyCreationForm s("home");
		gardener.signForm(s);
		gardener.executeForm(s);
	}

	std::cout << "\n--- 5. robotomy: run it a few times (50% success) ---" << std::endl;
	{
		Bureaucrat doctor("Doctor", 45);
		RobotomyRequestForm r("Bender");
		doctor.signForm(r);
		for (int i = 0; i < 4; i++)
			doctor.executeForm(r);
	}

	std::cout << "\n--- 6. pardon: too low to sign, then a boss does it ---" << std::endl;
	{
		Bureaucrat clerk("Clerk", 30);
		Bureaucrat boss("Boss", 3);
		PresidentialPardonForm p("Arthur Dent");
		clerk.signForm(p);
		boss.signForm(p);
		clerk.executeForm(p);
		boss.executeForm(p);
	}

	std::cout << "\n--- 7. execute() called directly: exception reaches main ---" << std::endl;
	try
	{
		Bureaucrat boss("Boss", 1);
		PresidentialPardonForm p("Ford Prefect");
		p.execute(boss);
	}
	catch (AForm::FormNotSignedException &e)
	{
		std::cout << "Caught: " << e.what() << std::endl;
	}

	std::cout << "\n--- 8. polymorphism through AForm pointers ---" << std::endl;
	{
		Bureaucrat boss("Boss", 1);
		AForm *forms[3];
		forms[0] = new ShrubberyCreationForm("garden");
		forms[1] = new RobotomyRequestForm("Marvin");
		forms[2] = new PresidentialPardonForm("Trillian");
		for (int i = 0; i < 3; i++)
		{
			boss.signForm(*forms[i]);
			boss.executeForm(*forms[i]);
		}
		for (int i = 0; i < 3; i++)
			delete forms[i];	// virtual destructor makes this safe
	}
	return 0;
}
