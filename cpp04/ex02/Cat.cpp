#include "Cat.hpp"

Cat::Cat() : AAnimal(), brain(new Brain())
{
	type = "Cat";
	std::cout << "Cat default constructor called" << std::endl;
}

/*
** Deep copy: allocate a brand-new Brain and copy the ideas into it.
** Copying the pointer itself (shallow copy) would make two Cats share one Brain,
** and the second destructor would delete it twice.
*/
Cat::Cat(const Cat &other) : AAnimal(other), brain(new Brain(*other.brain))
{
	std::cout << "Cat copy constructor called" << std::endl;
}

Cat	&Cat::operator=(const Cat &other)
{
	std::cout << "Cat copy assignment operator called" << std::endl;
	if (this != &other)
	{
		AAnimal::operator=(other);
		*brain = *other.brain;   // copy the contents, keep our own Brain
	}
	return (*this);
}

Cat::~Cat()
{
	delete brain;
	std::cout << "Cat destructor called" << std::endl;
}

void	Cat::makeSound() const
{
	std::cout << "Meow~" << std::endl;
}

std::string	Cat::getIdea(int index) const
{
	return (brain->getIdea(index));
}

void	Cat::setIdea(int index, const std::string &idea)
{
	brain->setIdea(index, idea);
}
