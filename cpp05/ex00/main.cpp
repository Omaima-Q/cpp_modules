#include "Bureaucrat.hpp"

int main(void)
{
	std::cout << "--- 1. valid bureaucrat + operator<< ---" << std::endl;
	try
	{
		Bureaucrat bob("Bob", 42);
		std::cout << bob << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << "\n--- 2. grade 0 in constructor (too high) ---" << std::endl;
	try
	{
		Bureaucrat god("God", 0);
		std::cout << god << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << "\n--- 3. grade 151 in constructor (too low) ---" << std::endl;
	try
	{
		Bureaucrat intern("Intern", 151);
		std::cout << intern << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << "\n--- 4. increment 2 -> 1, then 1 -> 0 throws ---" << std::endl;
	try
	{
		Bureaucrat alice("Alice", 2);
		alice.incrementGrade();
		std::cout << alice << std::endl;
		alice.incrementGrade();
		std::cout << alice << std::endl; // never reached
	}
	catch (Bureaucrat::GradeTooHighException &e)
	{
		std::cout << "Caught specifically: " << e.what() << std::endl;
	}

	std::cout << "\n--- 5. decrement 149 -> 150, then 150 -> 151 throws ---" << std::endl;
	try
	{
		Bureaucrat carl("Carl", 149);
		carl.decrementGrade();
		std::cout << carl << std::endl;
		carl.decrementGrade();
		std::cout << carl << std::endl; // never reached
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << "\n--- 6. copy and assignment ---" << std::endl;
	{
		Bureaucrat dan("Dan", 10);
		Bureaucrat copy(dan);
		Bureaucrat eve("Eve", 100);
		eve = dan;			// eve keeps her name, gets Dan's grade
		std::cout << copy << std::endl;
		std::cout << eve << std::endl;
	}
	return 0;
}
