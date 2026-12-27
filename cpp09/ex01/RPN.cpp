#include "RPN.hpp"
#include <cctype>
#include <limits>
#include <sstream>
#include <stdexcept>

RPN::RPN() {}

RPN::RPN(const RPN &other) : _numbers(other._numbers) {}

RPN &RPN::operator=(const RPN &other)
{
	if (this != &other)
		_numbers = other._numbers;
	return *this;
}

RPN::~RPN() {}

int RPN::popNumber()
{
	if (_numbers.empty())
		throw std::runtime_error("RPN: not enough numbers");

	int number = _numbers.top();
	_numbers.pop();
	return number;
}

void RPN::applyOperator(char op)
{
	// The last number pushed is the RIGHT one: "7 2 -" means 7 - 2
	// long, so that the calculation can't overflow before we check it
	long right = popNumber();
	long left = popNumber();
	long result;

	if (op == '+')
		result = left + right;
	else if (op == '-')
		result = left - right;
	else if (op == '*')
		result = left * right;
	else
	{
		if (right == 0)
			throw std::runtime_error("RPN: division by zero");
		result = left / right;
	}
	if (result > std::numeric_limits<int>::max() || result < std::numeric_limits<int>::min())
		throw std::runtime_error("RPN: result out of range");
	_numbers.push(static_cast<int>(result));
}

int RPN::evaluate(const std::string &expression)
{
	std::istringstream stream(expression);
	std::string        token;

	// Forget whatever a previous expression left behind
	while (!_numbers.empty())
		_numbers.pop();

	while (stream >> token)
	{
		if (token.size() != 1)
			throw std::runtime_error("RPN: invalid token");
		if (std::isdigit(static_cast<unsigned char>(token[0])))
			_numbers.push(token[0] - '0');
		else if (std::string("+-*/").find(token[0]) != std::string::npos)
			applyOperator(token[0]);
		else
			throw std::runtime_error("RPN: invalid token");
	}

	int result = popNumber();
	if (!_numbers.empty())
		throw std::runtime_error("RPN: too many numbers");
	return result;
}
