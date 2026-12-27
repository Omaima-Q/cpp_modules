#ifndef RPN_HPP
#define RPN_HPP

#include <list>
#include <stack>
#include <string>

class RPN
{
private:
	// std::stack uses a std::deque inside by default. We ask for a std::list
	// instead, so that std::deque is still unused and allowed in ex02.
	std::stack<int, std::list<int> > _numbers;

	int  popNumber();
	void applyOperator(char op);

public:
	RPN();
	RPN(const RPN &other);
	RPN &operator=(const RPN &other);
	~RPN();

	int evaluate(const std::string &expression);
};

#endif
