#include <iostream>
#include <string>
#include "Array.hpp"

template <typename T>
void printArray(const std::string &name, const Array<T> &array)
{
	std::cout << name << " (size " << array.size() << "): ";
	for (unsigned int i = 0; i < array.size(); i++)
		std::cout << "[" << array[i] << "] ";
	std::cout << std::endl;
}

template <typename T>
void tryIndex(Array<T> &array, int index)
{
	try
	{
		std::cout << "index " << index << ": ";
		std::cout << array[index] << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "exception: " << e.what() << std::endl;
	}
}

int main( void )
{
	std::cout << "--- Constructors ---" << std::endl;
	Array<int> empty;
	Array<int> numbers(5);
	printArray("empty", empty);
	printArray("numbers", numbers);

	std::cout << "--- Write with [] ---" << std::endl;
	for (unsigned int i = 0; i < numbers.size(); i++)
		numbers[i] = i * 10;
	printArray("numbers", numbers);

	std::cout << "--- Deep copy ---" << std::endl;
	Array<int> copy(numbers);
	Array<int> assigned;
	assigned = numbers;
	numbers[0] = 999;
	copy[1] = -1;
	printArray("numbers", numbers);
	printArray("copy", copy);
	printArray("assigned", assigned);

	std::cout << "--- Out of bounds ---" << std::endl;
	tryIndex(numbers, 4);
	tryIndex(numbers, 5);
	tryIndex(numbers, -1);
	tryIndex(empty, 0);

	std::cout << "--- Strings ---" << std::endl;
	Array<std::string> words(3);
	words[0] = "hello";
	words[1] = "42";
	printArray("words", words);

	std::cout << "--- Const array ---" << std::endl;
	const Array<int> constant(numbers);
	std::cout << "constant[2] = " << constant[2] << std::endl;
	// Must NOT compile: a const Array is read-only
	// constant[2] = 5;

	return 0;
}
