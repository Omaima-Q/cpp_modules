#include "ShrubberyCreationForm.hpp"
#include <fstream>

ShrubberyCreationForm::ShrubberyCreationForm(const std::string &target)
	: AForm("ShrubberyCreationForm", 145, 137), _target(target)
{
}

ShrubberyCreationForm::ShrubberyCreationForm(const ShrubberyCreationForm &other)
	: AForm(other), _target(other._target)
{
}

ShrubberyCreationForm &ShrubberyCreationForm::operator=(const ShrubberyCreationForm &other)
{
	if (this != &other)
	{
		AForm::operator=(other);
		_target = other._target;
	}
	return *this;
}

ShrubberyCreationForm::~ShrubberyCreationForm()
{
}

const std::string &ShrubberyCreationForm::getTarget() const
{
	return _target;
}

void ShrubberyCreationForm::executeAction() const
{
	std::ofstream file((_target + "_shrubbery").c_str());

	if (!file.is_open())
	{
		std::cout << "Error: could not create " << _target << "_shrubbery" << std::endl;
		return;
	}
	file
		<< "       _-_       " << std::endl
		<< "    /~~   ~~\\    " << std::endl
		<< " /~~         ~~\\ " << std::endl
		<< "{               }" << std::endl
		<< " \\  _-     -_  / " << std::endl
		<< "   ~  \\\\ //  ~   " << std::endl
		<< "_- -   | | _- _  " << std::endl
		<< "  _ -  | |   -_  " << std::endl
		<< "      // \\\\      " << std::endl
		<< std::endl
		<< "      /\\        " << std::endl
		<< "     /\\*\\       " << std::endl
		<< "    /\\O\\*\\      " << std::endl
		<< "   /*/\\/\\/\\     " << std::endl
		<< "  /\\O\\/\\*\\/\\    " << std::endl
		<< " /\\*\\/\\*\\/\\/\\   " << std::endl
		<< "/\\O\\/\\/*/\\/O/\\  " << std::endl
		<< "      ||        " << std::endl
		<< "      ||        " << std::endl;
	file.close();
}
