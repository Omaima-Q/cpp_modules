#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"

int	main(void)
{
	std::cout << "===== Subject test =====" << std::endl;
	{
		const Animal	*meta = new Animal();
		const Animal	*j = new Dog();
		const Animal	*i = new Cat();

		std::cout << "--- types ---" << std::endl;
		std::cout << meta->getType() << std::endl;
		std::cout << j->getType() << std::endl;
		std::cout << i->getType() << std::endl;

		std::cout << "--- sounds (virtual: real object decides) ---" << std::endl;
		meta->makeSound();
		j->makeSound();   // Dog sound
		i->makeSound();   // Cat sound

		std::cout << "--- delete through Animal* ---" << std::endl;
		delete meta;
		delete j;
		delete i;
	}

	std::cout << std::endl << "===== Wrong test =====" << std::endl;
	{
		const WrongAnimal	*w = new WrongCat();

		std::cout << w->getType() << std::endl;
		w->makeSound();   // WrongAnimal sound, because makeSound is not virtual

		const WrongCat	direct;
		direct.makeSound();   // WrongCat sound: the static type IS WrongCat here

		delete w;
	}

	std::cout << std::endl << "===== Array test =====" << std::endl;
	{
		const Animal	*zoo[4];

		zoo[0] = new Dog();
		zoo[1] = new Cat();
		zoo[2] = new Dog();
		zoo[3] = new Cat();
		for (int k = 0; k < 4; k++)
			zoo[k]->makeSound();
		for (int k = 0; k < 4; k++)
			delete zoo[k];
	}

	std::cout << std::endl << "===== Copy test =====" << std::endl;
	{
		Dog	a;
		Dog	b(a);
		Dog	c;

		c = a;
		b.makeSound();
		c.makeSound();
	}
	return (0);
}