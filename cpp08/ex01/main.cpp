#include "Span.hpp"
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <exception>
#include <iostream>
#include <limits>
#include <list>
#include <vector>

static void printSpans(const Span &sp)
{
	std::cout << "shortest: " << sp.shortestSpan()
			  << ", longest: " << sp.longestSpan() << std::endl;
}

static void subjectTest()
{
	std::cout << "--- subject test ---" << std::endl;
	Span sp = Span(5);
	sp.addNumber(6);
	sp.addNumber(3);
	sp.addNumber(17);
	sp.addNumber(9);
	sp.addNumber(11);
	std::cout << sp.shortestSpan() << std::endl;
	std::cout << sp.longestSpan() << std::endl;
}

static void exceptionTests()
{
	std::cout << "--- exceptions ---" << std::endl;
	Span sp(2);
	try
	{
		sp.shortestSpan();
	}
	catch (const std::exception &e)
	{
		std::cout << "empty: " << e.what() << std::endl;
	}
	sp.addNumber(1);
	try
	{
		sp.longestSpan();
	}
	catch (const std::exception &e)
	{
		std::cout << "one number: " << e.what() << std::endl;
	}
	sp.addNumber(2);
	try
	{
		sp.addNumber(3);
	}
	catch (const std::exception &e)
	{
		std::cout << "third number in Span(2): " << e.what() << std::endl;
	}
}

static void rangeTests()
{
	std::cout << "--- ranges ---" << std::endl;
	int              array[] = {100, -50, 7};
	std::list<int>   lst(array, array + 3);
	Span             sp(5);

	sp.addNumbers(lst.begin(), lst.end());
	printSpans(sp);
	try
	{
		sp.addNumbers(array, array + 3); // only 2 places left
	}
	catch (const std::exception &e)
	{
		std::cout << "range too big: " << e.what() << std::endl;
	}
}

static void bigTest()
{
	std::cout << "--- 100000 numbers ---" << std::endl;
	std::vector<int> numbers(100000);
	std::generate(numbers.begin(), numbers.end(), std::rand);

	Span sp(100000);
	sp.addNumbers(numbers.begin(), numbers.end());
	printSpans(sp);
}

static void extraTests()
{
	std::cout << "--- limits, duplicates, copy ---" << std::endl;
	Span limits(2);
	limits.addNumber(std::numeric_limits<int>::min());
	limits.addNumber(std::numeric_limits<int>::max());
	printSpans(limits);

	Span original(3);
	original.addNumber(4);
	original.addNumber(4);
	Span copy(original);
	copy.addNumber(10);
	printSpans(original); // must not be affected by the copy
	printSpans(copy);
}

int main()
{
	std::srand(std::time(NULL));
	try
	{
		subjectTest();
		exceptionTests();
		rangeTests();
		bigTest();
		extraTests();
	}
	catch (const std::exception &e)
	{
		std::cerr << "Unexpected error: " << e.what() << std::endl;
		return 1;
	}
	return 0;
}
