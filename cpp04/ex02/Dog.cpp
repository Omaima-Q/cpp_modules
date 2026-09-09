#include "Dog.hpp"

Dog::Dog() : AAnimal(), brain(new Brain())
{
	type = "Dog";
	std::cout << "Dog default constructor called" << std::endl;
}

/*
** Deep copy: allocate a brand-new Brain and copy the ideas into it.
** Copying the pointer itself (shallow copy) would make two Dogs share one Brain,
** and the second destructor would delete it twice.
*/
Dog::Dog(const Dog &other) : AAnimal(other), brain(new Brain(*other.brain))
{
	std::cout << "Dog copy constructor called" << std::endl;
}

Dog	&Dog::operator=(const Dog &other)
{
	std::cout << "Dog copy assignment operator called" << std::endl;
	if (this != &other)
	{
		AAnimal::operator=(other);
		*brain = *other.brain;   // copy the contents, keep our own Brain
	}
	return (*this);
}

Dog::~Dog()
{
	delete brain;
	std::cout << "Dog destructor called" << std::endl;
}

void	Dog::makeSound() const
{
	std::cout << "Woof! Woof!" << std::endl;
}

std::string	Dog::getIdea(int index) const
{
	return (brain->getIdea(index));
}

void	Dog::setIdea(int index, const std::string &idea)
{
	brain->setIdea(index, idea);
}
