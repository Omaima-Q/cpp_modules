#include "ClapTrap.hpp"

int main()
{
	std::cout << "\n===== TEST 1: basic constructor + attack/repair =====\n" << std::endl;
	{
		ClapTrap cla("CLA-1");
		cla.attack("a training dummy");
		cla.beRepaired(5);
	}

	std::cout << "\n===== TEST 2: draining energy points (10 attacks) =====\n" << std::endl;
	{
		ClapTrap cla("CLA-2");
		for (int i = 0; i < 11; i++)
			cla.attack("a wall");
	}

	std::cout << "\n===== TEST 3: taking lethal damage, then trying to act =====\n" << std::endl;
	{
		ClapTrap cla("CLA-3");
		cla.takeDamage(15);
		cla.attack("anything");
		cla.beRepaired(5);
		cla.takeDamage(3);
	}

	std::cout << "\n===== TEST 4: default constructor =====\n" << std::endl;
	{
		ClapTrap def;
		def.attack("something");
	}

	std::cout << "\n===== TEST 5: copy constructor and copy assignment =====\n" << std::endl;
	{
		ClapTrap original("Original");
		original.takeDamage(4);

		ClapTrap copy(original);
		copy.attack("copy-target");

		ClapTrap another("Another");
		another = original;
		another.attack("assign-target");
	}

	std::cout << "\n===== End of tests =====\n" << std::endl;
	return (0);
}
