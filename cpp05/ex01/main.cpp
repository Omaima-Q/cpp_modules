#include "Bureaucrat.hpp"
#include "Form.hpp"

int main(void)
{
	std::cout << "--- 1. create a form and print it ---" << std::endl;
	try
	{
		Form vacation("Vacation Request", 50, 25);
		std::cout << vacation << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << "\n--- 2. form with grade 0 (too high) ---" << std::endl;
	try
	{
		Form vacation("Vacation Request", 0, 10);
		std::cout << vacation << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << "\n--- 3. form with grade 151 (too low) ---" << std::endl;
	try
	{
		Form vacation("Vacation Request", 10, 151);
		std::cout << vacation << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << "\n--- 4. Bob (100) cannot sign (needs 50) ---" << std::endl;
	try
	{
		Bureaucrat bob("Bob", 100);
		Form vacation("Vacation Request", 50, 25);
		bob.signForm(vacation);
		std::cout << vacation << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << "\n--- 5. Alice (50) can sign (needs 50) ---" << std::endl;
	try
	{
		Bureaucrat alice("Alice", 50);
		Form vacation("Vacation Request", 50, 25);
		alice.signForm(vacation);
		std::cout << vacation << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << "\n--- 6. beSigned() called directly: exception reaches main ---" << std::endl;
	try
	{
		Bureaucrat bob("Bob", 100);
		Form vacation("Vacation Request", 50, 25);
		vacation.beSigned(bob);
		std::cout << "this line is never printed" << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	return 0;
}
