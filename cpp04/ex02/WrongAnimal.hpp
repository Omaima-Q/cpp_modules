#ifndef WRONGAANIMAL_HPP
# define WRONGAANIMAL_HPP

# include <iostream>
# include <string>

/*
** Same as AAnimal, but makeSound() is NOT virtual.
** Calling it through a WrongAnimal* will always run the WrongAnimal version,
** even when the object is really a WrongCat.
*/
class WrongAnimal
{
protected:
	std::string	type;

public:
	WrongAnimal();
	WrongAnimal(const WrongAnimal &other);
	WrongAnimal	&operator=(const WrongAnimal &other);
	virtual ~WrongAnimal();   // kept virtual so delete through base pointer still cleans up properly

	std::string	getType() const;
	void		makeSound() const;   // NOT virtual on purpose
};

#endif
