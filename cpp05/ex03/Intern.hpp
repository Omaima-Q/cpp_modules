#ifndef INTERN_HPP
# define INTERN_HPP

# include <string>
# include "AForm.hpp"

class Intern
{
	private:
		// One "factory" member function per form type. They all share the
		// same signature, so makeForm() can keep them in an array of
		// pointers to member functions.
		AForm	*makeShrubbery(const std::string &target) const;
		AForm	*makeRobotomy(const std::string &target) const;
		AForm	*makePardon(const std::string &target) const;

	public:
		Intern();
		Intern(const Intern &other);
		Intern &operator=(const Intern &other);
		~Intern();

		AForm	*makeForm(const std::string &formName, const std::string &target) const;
};

#endif
