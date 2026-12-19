#include "identify.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"

#include <iostream>
#include <cstdlib>
#include <exception>	// std::exception (std::bad_cast derives from it)

Base* generate(void)
{
	switch (std::rand() % 3)
	{
	case 0:
		std::cout << "[generate] created A" << std::endl;
		return new A;
	case 1:
		std::cout << "[generate] created B" << std::endl;
		return new B;
	default:
		std::cout << "[generate] created C" << std::endl;
		return new C;
	}
}

// With pointers, a failed dynamic_cast returns NULL.
void identify(Base* p)
{
	if (dynamic_cast<A*>(p) != NULL)
		std::cout << "A" << std::endl;
	else if (dynamic_cast<B*>(p) != NULL)
		std::cout << "B" << std::endl;
	else if (dynamic_cast<C*>(p) != NULL)
		std::cout << "C" << std::endl;
	else
		std::cout << "Unknown type" << std::endl;
}

// With references there is no NULL: a failed dynamic_cast throws
// std::bad_cast. We catch it as std::exception so <typeinfo> isn't needed.
void identify(Base& p)
{
	try
	{
		A& ref = dynamic_cast<A&>(p);
		static_cast<void>(ref);
		std::cout << "A" << std::endl;
		return;
	}
	catch (std::exception&) {}

	try
	{
		B& ref = dynamic_cast<B&>(p);
		static_cast<void>(ref);
		std::cout << "B" << std::endl;
		return;
	}
	catch (std::exception&) {}

	try
	{
		C& ref = dynamic_cast<C&>(p);
		static_cast<void>(ref);
		std::cout << "C" << std::endl;
		return;
	}
	catch (std::exception&) {}

	std::cout << "Unknown type" << std::endl;
}
