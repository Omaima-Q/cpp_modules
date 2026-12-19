 #include "identify.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>

int main()
{
	std::srand(static_cast<unsigned int>(std::time(NULL)));

	for (int i = 0; i < 5; i++)
	{
		std::cout << "--- Test " << i + 1 << " ---" << std::endl;
		Base* p = generate();

		std::cout << "identify(Base*): ";
		identify(p);
		std::cout << "identify(Base&): ";
		identify(*p);

		delete p;
	}

	std::cout << "--- NULL pointer ---" << std::endl;
	std::cout << "identify(Base*): ";
	identify(NULL);
	return 0;
}
