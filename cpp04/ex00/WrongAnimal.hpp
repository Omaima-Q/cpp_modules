#ifndef WRONGANIMAL_HPP
# define WRONGANIMAL_HPP

# include <iostream>
# include <string>

/*
** Same as Animal, but makeSound() is NOT virtual.
** Calling it through a WrongAnimal* will always run the WrongAnimal version,
** even when the object is really a WrongCat.
*/
class WrongAnimal
{
protected:
	std::string	_type;

public:
	WrongAnimal();
	WrongAnimal(const WrongAnimal &other);
	WrongAnimal	&operator=(const WrongAnimal &other);
	virtual ~WrongAnimal();   // kept virtual so delete through base pointer still cleans up properly

	std::string	getType() const;
	void		makeSound() const;   // NOT virtual on purpose
};

#endif
