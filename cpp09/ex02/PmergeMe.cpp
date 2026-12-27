#include "PmergeMe.hpp"
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <time.h>

PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe &other) : _vector(other._vector), _deque(other._deque) {}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
	if (this != &other)
	{
		_vector = other._vector;
		_deque = other._deque;
	}
	return *this;
}

PmergeMe::~PmergeMe() {}

// Accepts digits only, from 1 to INT_MAX
int PmergeMe::parseNumber(const char *text)
{
	long number = 0;

	for (std::size_t i = 0; text[i] != '\0'; ++i)
	{
		if (!std::isdigit(static_cast<unsigned char>(text[i])))
			throw std::runtime_error("PmergeMe: not a positive integer");
		number = number * 10 + (text[i] - '0');
		if (number > std::numeric_limits<int>::max())
			throw std::runtime_error("PmergeMe: number too large");
	}
	if (number == 0)
		throw std::runtime_error("PmergeMe: not a positive integer");
	return static_cast<int>(number);
}

double PmergeMe::nowInMicroseconds()
{
	struct timespec now;

	clock_gettime(CLOCK_MONOTONIC, &now);
	return now.tv_sec * 1000000.0 + now.tv_nsec / 1000.0;
}

void PmergeMe::sortVector(std::vector<int> &numbers, std::size_t blockSize)
{
	std::size_t blocks = numbers.size() / blockSize;
	std::size_t pairs = blocks / 2;

	if (pairs == 0)
		return;

	// 1. Compare the blocks two by two, and put the bigger one on the right
	for (std::size_t i = 0; i < pairs; ++i)
	{
		std::vector<int>::iterator left = numbers.begin() + i * 2 * blockSize;
		std::vector<int>::iterator right = left + blockSize;

		if (*(right - 1) > *(right + blockSize - 1))
			std::swap_ranges(left, right, right);
	}

	// 2. Sort the pairs by their bigger number: each pair becomes one block
	sortVector(numbers, blockSize * 2);

	// 3. Main chain: b1, a1, a2, a3... We store where each block starts.
	//    b1 is smaller than a1, so it goes first without any comparison.
	std::vector<std::size_t> chain;
	chain.push_back(0);
	for (std::size_t i = 0; i < pairs; ++i)
		chain.push_back((i * 2 + 1) * blockSize);

	// 4. Insert the other b's, in the order b3 b2, b5 b4, b11 ... b6, ...
	//    A block without a partner is simply the last b.
	std::size_t pending = pairs + blocks % 2;
	std::size_t previous = 1;
	std::size_t current = 3;
	std::size_t searchSize = 3;

	while (previous < pending)
	{
		for (std::size_t b = std::min(current, pending); b > previous; --b)
		{
			std::size_t start = (b - 1) * 2 * blockSize;
			int         value = numbers[start + blockSize - 1];
			std::size_t low = 0;
			std::size_t high = std::min(searchSize, chain.size());

			// Binary search, only in the part where b can be
			while (low < high)
			{
				std::size_t middle = (low + high) / 2;

				if (value < numbers[chain[middle] + blockSize - 1])
					high = middle;
				else
					low = middle + 1;
			}
			chain.insert(chain.begin() + low, start);
		}
		std::size_t next = current + 2 * previous;
		previous = current;
		current = next;
		searchSize = searchSize * 2 + 1;
	}

	// 5. Copy the blocks in their new order. Leftover numbers stay at the end.
	std::vector<int> sorted;
	for (std::size_t i = 0; i < chain.size(); ++i)
	{
		std::vector<int>::iterator start = numbers.begin() + chain[i];
		sorted.insert(sorted.end(), start, start + blockSize);
	}
	std::copy(sorted.begin(), sorted.end(), numbers.begin());
}

void PmergeMe::sortDeque(std::deque<int> &numbers, std::size_t blockSize)
{
	std::size_t blocks = numbers.size() / blockSize;
	std::size_t pairs = blocks / 2;

	if (pairs == 0)
		return;

	// 1. Compare the blocks two by two, and put the bigger one on the right
	for (std::size_t i = 0; i < pairs; ++i)
	{
		std::deque<int>::iterator left = numbers.begin() + i * 2 * blockSize;
		std::deque<int>::iterator right = left + blockSize;

		if (*(right - 1) > *(right + blockSize - 1))
			std::swap_ranges(left, right, right);
	}

	// 2. Sort the pairs by their bigger number: each pair becomes one block
	sortDeque(numbers, blockSize * 2);

	// 3. Main chain: b1, a1, a2, a3... We store where each block starts.
	//    b1 is smaller than a1, so it goes first without any comparison.
	std::deque<std::size_t> chain;
	chain.push_back(0);
	for (std::size_t i = 0; i < pairs; ++i)
		chain.push_back((i * 2 + 1) * blockSize);

	// 4. Insert the other b's, in the order b3 b2, b5 b4, b11 ... b6, ...
	//    A block without a partner is simply the last b.
	std::size_t pending = pairs + blocks % 2;
	std::size_t previous = 1;
	std::size_t current = 3;
	std::size_t searchSize = 3;

	while (previous < pending)
	{
		for (std::size_t b = std::min(current, pending); b > previous; --b)
		{
			std::size_t start = (b - 1) * 2 * blockSize;
			int         value = numbers[start + blockSize - 1];
			std::size_t low = 0;
			std::size_t high = std::min(searchSize, chain.size());

			// Binary search, only in the part where b can be
			while (low < high)
			{
				std::size_t middle = (low + high) / 2;

				if (value < numbers[chain[middle] + blockSize - 1])
					high = middle;
				else
					low = middle + 1;
			}
			chain.insert(chain.begin() + low, start);
		}
		std::size_t next = current + 2 * previous;
		previous = current;
		current = next;
		searchSize = searchSize * 2 + 1;
	}

	// 5. Copy the blocks in their new order. Leftover numbers stay at the end.
	std::deque<int> sorted;
	for (std::size_t i = 0; i < chain.size(); ++i)
	{
		std::deque<int>::iterator start = numbers.begin() + chain[i];
		sorted.insert(sorted.end(), start, start + blockSize);
	}
	std::copy(sorted.begin(), sorted.end(), numbers.begin());
}

void PmergeMe::run(int count, char **arguments)
{
	_vector.clear();
	_deque.clear();

	// Each timer covers everything: filling the container and sorting it
	double start = nowInMicroseconds();
	for (int i = 0; i < count; ++i)
		_vector.push_back(parseNumber(arguments[i]));
	sortVector(_vector, 1);
	double vectorTime = nowInMicroseconds() - start;

	start = nowInMicroseconds();
	for (int i = 0; i < count; ++i)
		_deque.push_back(parseNumber(arguments[i]));
	sortDeque(_deque, 1);
	double dequeTime = nowInMicroseconds() - start;

	std::cout << "Before:";
	for (int i = 0; i < count; ++i)
		std::cout << " " << parseNumber(arguments[i]);
	std::cout << std::endl << "After:";
	for (std::size_t i = 0; i < _vector.size(); ++i)
		std::cout << " " << _vector[i];
	std::cout << std::endl << std::fixed << std::setprecision(3);
	std::cout << "Time to process a range of " << _vector.size()
			  << " elements with std::vector : " << vectorTime << " us" << std::endl;
	std::cout << "Time to process a range of " << _deque.size()
			  << " elements with std::deque : " << dequeTime << " us" << std::endl;
}
