#include "easyfind.hpp"
#include <deque>
#include <exception>
#include <iostream>
#include <iterator>
#include <list>
#include <vector>

template <typename T>
void test(const char *name, T &container, int value)
{
	std::cout << name << ", looking for " << value << ": ";
	try
	{
		typename T::iterator it = easyfind(container, value);
		std::cout << "found " << *it << " at index "
				  << std::distance(container.begin(), it) << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}
}

int main()
{
	int numbers[] = {5, 10, 20, 10, 42};

	std::vector<int> vec(numbers, numbers + 5);
	std::list<int> lst(numbers, numbers + 5);
	std::deque<int> deq(numbers, numbers + 5);
	std::vector<int> empty;

	test("vector", vec, 42);
	test("vector", vec, 10); // duplicate: must return index 1, not 3
	test("vector", vec, 99);
	test("list", lst, 20);
	test("deque", deq, 5);
	test("empty vector", empty, 1);

	// The iterator points to the real element, so we can modify it
	*easyfind(vec, 42) = 100;
	std::cout << "last element is now " << vec.back() << std::endl;
	return 0;
}
