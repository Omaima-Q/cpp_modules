/* ************************************************************************** */
/*                                                                            */
/*   main.cpp                                                               */
/*   Module 03 - Exercise 00 : "Aaaaand... OPEN!"                           */
/*                                                                            */
/* ************************************************************************** */

#include "ClapTrap.hpp"

int main()
{
	std::cout << "\n===== TEST 1: basic constructor + attack/repair =====\n" << std::endl;
	{
		ClapTrap cla("CLA-1");
		cla.attack("a training dummy");
		cla.beRepaired(5);
	}
	// cla goes out of scope here -> destructor called automatically

	std::cout << "\n===== TEST 2: draining energy points (10 attacks) =====\n" << std::endl;
	{
		ClapTrap cla("CLA-2");
		for (int i = 0; i < 11; i++) // 11th attack should fail: energy hits 0 after 10
			cla.attack("a wall");
	}

	std::cout << "\n===== TEST 3: taking lethal damage, then trying to act =====\n" << std::endl;
	{
		ClapTrap cla("CLA-3");
		cla.takeDamage(15);  // more than 10 hit points -> should clamp to 0, not underflow
		cla.attack("anything");   // should refuse: no hit points
		cla.beRepaired(5);        // should refuse: no hit points
		cla.takeDamage(3);        // should refuse: already destroyed
	}

	std::cout << "\n===== TEST 4: default constructor =====\n" << std::endl;
	{
		ClapTrap def;
		def.attack("something");
	}

	std::cout << "\n===== TEST 5: copy constructor and copy assignment =====\n" << std::endl;
	{
		ClapTrap original("Original");
		original.takeDamage(4); // hit points now 6

		ClapTrap copy(original);       // copy constructor
		copy.attack("copy-target");    // should reflect copied state (6 hp, 10 energy before this call)

		ClapTrap another("Another");
		another = original;            // copy assignment operator
		another.attack("assign-target");
	}

	std::cout << "\n===== End of tests =====\n" << std::endl;
	return (0);
}
