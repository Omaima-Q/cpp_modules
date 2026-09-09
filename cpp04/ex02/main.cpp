#include "AAnimal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"

/*
** Test 1: the main() given in the subject.
*/
static void	subjectTest(void)
{
	std::cout << "===== 1. Subject main =====" << std::endl;
	const AAnimal* j = new Dog();
	const AAnimal* i = new Cat();
	delete j;//should not create a leak
	delete i;
}

/*
** Test 2: array of AAnimal*, half Dogs, half Cats, deleted as Animals.
*/
static void	arrayTest(void)
{
	const int	count = 6;
	const AAnimal	*animals[count];

	std::cout << std::endl << "===== 2. Array of " << count << " Animals =====" << std::endl;
	for (int k = 0; k < count; k++)
	{
		if (k < count / 2)
			animals[k] = new Dog();
		else
			animals[k] = new Cat();
	}
	std::cout << "--- sounds ---" << std::endl;
	for (int k = 0; k < count; k++)
	{
		std::cout << animals[k]->getType() << ": ";
		animals[k]->makeSound();
	}
	std::cout << "--- delete every AAnimal through AAnimal* ---" << std::endl;
	for (int k = 0; k < count; k++)
		delete animals[k];
}

/*
** Test 3: copy constructor must be a deep copy.
** Change an idea in the copy; the original must not change.
** Destroy the original first; the copy must still be usable.
*/
static void	deepCopyConstructorTest(void)
{
	std::cout << std::endl << "===== 3. Deep copy (copy constructor) =====" << std::endl;
	Dog	*original = new Dog();
	original->setIdea(0, "chase the ball");
	original->setIdea(1, "nap in the sun");

	Dog	*copy = new Dog(*original);
	copy->setIdea(0, "dig a hole");

	std::cout << "original idea 0: " << original->getIdea(0) << std::endl;
	std::cout << "copy     idea 0: " << copy->getIdea(0) << std::endl;
	std::cout << "copy     idea 1: " << copy->getIdea(1) << " (copied from original)" << std::endl;

	std::cout << "--- deleting the original ---" << std::endl;
	delete original;
	std::cout << "copy still alive, idea 1: " << copy->getIdea(1) << std::endl;
	delete copy;
}

/*
** Test 4: copy assignment operator must also be a deep copy.
*/
static void	deepCopyAssignmentTest(void)
{
	std::cout << std::endl << "===== 4. Deep copy (assignment operator) =====" << std::endl;
	Cat	a;
	Cat	b;

	a.setIdea(0, "knock things off the table");
	b = a;
	b.setIdea(0, "ignore the human");

	std::cout << "a idea 0: " << a.getIdea(0) << std::endl;
	std::cout << "b idea 0: " << b.getIdea(0) << std::endl;

	std::cout << "--- self assignment must not break anything ---" << std::endl;
	Cat	*same = &a;
	a = *same;   // same object on both sides, reached through a pointer
	std::cout << "a idea 0: " << a.getIdea(0) << std::endl;
}

/*
** Test 5: the Brain on its own, plus the last index.
*/
static void	brainTest(void)
{
	std::cout << std::endl << "===== 5. Brain alone =====" << std::endl;
	Brain	b1;
	b1.setIdea(99, "last idea");
	b1.setIdea(100, "out of range, ignored");

	Brain	b2(b1);
	std::cout << "b2 idea 99: " << b2.getIdea(99) << std::endl;
	std::cout << "b2 idea 100: \"" << b2.getIdea(100) << "\" (out of range -> empty)" << std::endl;
}

/*
** Test 6: AAnimal is abstract. Uncomment either line and the build fails with
** "allocating an object of abstract class type 'AAnimal'" (or similar).
** Pointers and references to AAnimal are still fine: that is how polymorphism works.
*/
static void	abstractTest(void)
{
	std::cout << std::endl << "===== 6. AAnimal cannot be instantiated =====" << std::endl;
	// AAnimal	a;                     // compile error: AAnimal is abstract
	// AAnimal	*p = new AAnimal();    // compile error: AAnimal is abstract

	const AAnimal	*ptr = new Dog();   // fine: pointer to abstract type
	const Cat		cat;
	const AAnimal	&ref = cat;         // fine: reference to abstract type

	std::cout << "through AAnimal* : ";
	ptr->makeSound();
	std::cout << "through AAnimal& : ";
	ref.makeSound();
	delete ptr;
}

/*
** Test 7: the Wrong classes still behave as in ex00.
*/
static void	wrongTest(void)
{
	std::cout << std::endl << "===== 7. Wrong classes =====" << std::endl;
	const WrongAnimal	*w = new WrongCat();
	w->makeSound(); // WrongAnimal sound
	delete w;
}

int	main(void)
{
	subjectTest();
	arrayTest();
	deepCopyConstructorTest();
	deepCopyAssignmentTest();
	brainTest();
	abstractTest();
	wrongTest();
	return 0;
}
