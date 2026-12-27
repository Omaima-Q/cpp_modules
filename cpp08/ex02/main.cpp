#include "MutantStack.hpp"
#include <algorithm>
#include <iostream>
#include <list>
#include <stack>
#include <string>

static void mutantStackTest()
{
	std::cout << "--- subject test: MutantStack ---" << std::endl;
	MutantStack<int> mstack;
	mstack.push(5);
	mstack.push(17);
	std::cout << mstack.top() << std::endl;
	mstack.pop();
	std::cout << mstack.size() << std::endl;
	mstack.push(3);
	mstack.push(5);
	mstack.push(737);
	mstack.push(0);
	MutantStack<int>::iterator it = mstack.begin();
	MutantStack<int>::iterator ite = mstack.end();
	++it;
	--it;
	while (it != ite)
	{
		std::cout << *it << std::endl;
		++it;
	}
	std::stack<int> s(mstack);
	std::cout << "std::stack copy has size " << s.size() << std::endl;
}

// Same steps with std::list: the numbers printed must be the same
static void listTest()
{
	std::cout << "--- subject test: std::list ---" << std::endl;
	std::list<int> lst;
	lst.push_back(5);
	lst.push_back(17);
	std::cout << lst.back() << std::endl;
	lst.pop_back();
	std::cout << lst.size() << std::endl;
	lst.push_back(3);
	lst.push_back(5);
	lst.push_back(737);
	lst.push_back(0);
	std::list<int>::iterator it = lst.begin();
	std::list<int>::iterator ite = lst.end();
	++it;
	--it;
	while (it != ite)
	{
		std::cout << *it << std::endl;
		++it;
	}
	std::list<int> s(lst);
	std::cout << "std::list copy has size " << s.size() << std::endl;
}

static void printStack(const MutantStack<int> &stack)
{
	for (MutantStack<int>::const_iterator it = stack.begin(); it != stack.end(); ++it)
		std::cout << *it << " ";
	std::cout << std::endl;
}

static void extraTests()
{
	std::cout << "--- algorithms ---" << std::endl;
	MutantStack<int> stack;
	stack.push(30);
	stack.push(10);
	stack.push(20);
	printStack(stack);
	std::sort(stack.begin(), stack.end());
	printStack(stack);

	std::cout << "--- copies are independent ---" << std::endl;
	MutantStack<int> copy(stack);
	MutantStack<int> assigned;
	assigned = stack;
	*copy.begin() = 999;
	assigned.pop();
	printStack(stack);
	printStack(copy);
	printStack(assigned);

	std::cout << "--- strings ---" << std::endl;
	MutantStack<std::string> words;
	words.push("hello");
	words.push("mutant");
	for (MutantStack<std::string>::iterator it = words.begin(); it != words.end(); ++it)
		std::cout << *it << " (" << it->size() << " letters)" << std::endl;

	std::cout << "--- empty stack ---" << std::endl;
	MutantStack<int> empty;
	std::cout << "empty: " << empty.empty()
			  << ", begin == end: " << (empty.begin() == empty.end()) << std::endl;
}

int main()
{
	mutantStackTest();
	listTest();
	extraTests();
	return 0;
}
