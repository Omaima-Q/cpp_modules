#include <iostream>
#include <string>
#include "iter.hpp"

template <typename T>
void print(const T &value)
{
	std::cout << value << " ";
}

template <typename T>
void doubleValue(T &value)
{
	value = value + value;
}

void addExclamation(std::string &str)
{
	str += "!";
}

int main( void )
{
	int numbers[] = {1, 2, 3, 4};
	std::cout << "int array:         ";
	::iter(numbers, 4, print<int>);
	std::cout << std::endl;

	::iter(numbers, 4, doubleValue<int>);
	std::cout << "after doubleValue: ";
	::iter(numbers, 4, print<int>);
	std::cout << std::endl;

	std::string words[] = {"hello", "42", "Abu Dhabi"};
	::iter(words, 3, addExclamation);
	std::cout << "string array:      ";
	::iter(words, 3, print<std::string>);
	std::cout << std::endl;

	const double constants[] = {3.14, 2.71, 1.41};
	std::cout << "const array:       ";
	::iter(constants, 3, print<double>);
	std::cout << std::endl;

	// Must NOT compile: a const array cannot be modified
	// ::iter(constants, 3, doubleValue<double>);

	return 0;
}
