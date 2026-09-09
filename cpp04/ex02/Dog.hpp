#ifndef DOG_HPP
# define DOG_HPP

# include "AAnimal.hpp"
# include "Brain.hpp"

class Dog : public AAnimal
{
private:
	Brain	*brain;   // owned by this Dog: created with new, released with delete

public:
	Dog();
	Dog(const Dog &other);
	Dog	&operator=(const Dog &other);
	virtual ~Dog();

	virtual void	makeSound() const;

	std::string	getIdea(int index) const;
	void		setIdea(int index, const std::string &idea);
};

#endif
