#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "Intern.hpp"
#include <cstdlib>
#include <ctime>

int main(void)
{
	std::srand(std::time(NULL));

	std::cout << "--- 1. the example from the subject ---" << std::endl;
	{
		Intern someRandomIntern;
		AForm *rrf;

		rrf = someRandomIntern.makeForm("robotomy request", "Bender");
		if (rrf)
		{
			std::cout << *rrf << std::endl;
			delete rrf;
		}
	}

	std::cout << "\n--- 2. the other two forms ---" << std::endl;
	{
		Intern intern;
		AForm *s = intern.makeForm("shrubbery creation", "home");
		AForm *p = intern.makeForm("presidential pardon", "Arthur Dent");
		if (s)
		{
			std::cout << *s << std::endl;
			delete s;
		}
		if (p)
		{
			std::cout << *p << std::endl;
			delete p;
		}
	}

	std::cout << "\n--- 3. unknown form name ---" << std::endl;
	{
		Intern intern;
		AForm *f = intern.makeForm("coffee making", "kitchen");
		if (f == NULL)
			std::cout << "makeForm returned NULL, nothing to delete" << std::endl;
		f = intern.makeForm("Robotomy Request", "Bender"); // case matters
		if (f)
			delete f;
	}

	std::cout << "\n--- 4. intern-made form goes through the full pipeline ---" << std::endl;
	{
		Intern intern;
		Bureaucrat boss("Boss", 1);
		Bureaucrat clerk("Clerk", 100);
		AForm *p = intern.makeForm("presidential pardon", "Ford Prefect");

		if (p)
		{
			clerk.signForm(*p);		// too low
			boss.signForm(*p);
			clerk.executeForm(*p);	// too low
			boss.executeForm(*p);
			delete p;
		}
	}
	return 0;
}
