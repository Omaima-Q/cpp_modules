#ifndef SPAN_HPP
#define SPAN_HPP

#include <cstddef>
#include <iterator>
#include <stdexcept>
#include <vector>

class Span
{
private:
	unsigned int     _maxSize;
	std::vector<int> _numbers;

public:
	Span();
	Span(unsigned int n);
	Span(const Span &other);
	Span &operator=(const Span &other);
	~Span();

	void         addNumber(int number);
	unsigned int shortestSpan() const;
	unsigned int longestSpan() const;

	// Adds every element in [first, last), or throws and adds nothing
	template <typename Iterator>
	void addNumbers(Iterator first, Iterator last)
	{
		std::size_t count = std::distance(first, last);

		if (count > _maxSize - _numbers.size())
			throw std::runtime_error("Span: not enough space for this range");
		_numbers.insert(_numbers.end(), first, last);
	}
};

#endif
