#ifndef ANIMAL_HPP
# define ANIMAL_HPP

# include <iostream>
# include <string>

class Animal
{
protected:
	std::string	_type;

public:
	Animal();
	Animal(const Animal &other);
	Animal	&operator=(const Animal &other);
	virtual ~Animal();            // virtual: deleting through Animal* must run the child destructor too

	std::string		getType() const;
	virtual void	makeSound() const;   // virtual: decided at run time from the real object
};

#endif
