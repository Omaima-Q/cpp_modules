#ifndef AANIMAL_HPP
# define AANIMAL_HPP

# include <iostream>
# include <string>

class AAnimal
{
protected:
	std::string	type;

public:
	AAnimal();
	AAnimal(const AAnimal &other);
	AAnimal	&operator=(const AAnimal &other);
	virtual ~AAnimal();            // virtual: deleting through AAnimal* must run the child destructor too

	std::string		getType() const;
	virtual void	makeSound() const = 0;   // pure virtual: no body here, so AAnimal is abstract
	                                         // and cannot be instantiated; Dog and Cat must define it
};

#endif
