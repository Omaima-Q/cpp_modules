#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <cstddef>
#include <deque>
#include <vector>

class PmergeMe
{
private:
	std::vector<int> _vector;
	std::deque<int>  _deque;

	static int    parseNumber(const char *text);
	static double nowInMicroseconds();

	// A "block" is a group of blockSize numbers, represented by its LAST number
	static void sortVector(std::vector<int> &numbers, std::size_t blockSize);
	static void sortDeque(std::deque<int> &numbers, std::size_t blockSize);

public:
	PmergeMe();
	PmergeMe(const PmergeMe &other);
	PmergeMe &operator=(const PmergeMe &other);
	~PmergeMe();

	void run(int count, char **arguments);
};

#endif
