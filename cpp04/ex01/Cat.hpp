#ifndef CAT_HPP
# define CAT_HPP

# include "Animal.hpp"
# include "Brain.hpp"

class Cat : public Animal
{
private:
	Brain	*brain;   // owned by this Cat: created with new, released with delete

public:
	Cat();
	Cat(const Cat &other);
	Cat	&operator=(const Cat &other);
	virtual ~Cat();

	virtual void	makeSound() const;

	std::string	getIdea(int index) const;
	void		setIdea(int index, const std::string &idea);
};

#endif
