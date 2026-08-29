/* ************************************************************************** */
/*                                                                            */
/*   main.cpp                                                               */
/*   Module 03 - ex00 (ClapTrap) + ex01 (ScavTrap)                          */
/*                                                                            */
/* ************************************************************************** */

#include "ClapTrap.hpp"
#include "ScavTrap.hpp"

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

	std::cout << "\n===== TEST 6: ScavTrap construction/destruction CHAINING =====\n" << std::endl;
	std::cout << "watch the order: ClapTrap ctor THEN ScavTrap ctor on the way in,\n"
	              "ScavTrap dtor THEN ClapTrap dtor on the way out.\n" << std::endl;
	{
		ScavTrap serena("Serena");
		(void)serena; // just to show the chaining on construction/destruction
	}
	// serena goes out of scope here -> destructors chain in reverse order

	std::cout << "\n===== TEST 7: ScavTrap stats differ from ClapTrap =====\n" << std::endl;
	{
		ScavTrap serena("Serena");
		serena.attack("a rival robot");  // should say 20 damage (not 0 like ClapTrap)
		serena.guardGate();
	}

	std::cout << "\n===== TEST 8: ScavTrap energy/hit point limits (inherited logic) =====\n" << std::endl;
	{
		ScavTrap serena("Serena-2");
		serena.takeDamage(150);   // 100 hp, should clamp to 0 not underflow
		serena.attack("anything"); // should refuse: no hit points
		serena.guardGate();        // guardGate has no restriction, always works
	}

	std::cout << "\n===== TEST 9: ScavTrap copy constructor / assignment =====\n" << std::endl;
	{
		ScavTrap original("Original-Scav");
		original.takeDamage(30); // 100 -> 70 hp

		ScavTrap copy(original);        // copy constructor (chains to ClapTrap's)
		copy.attack("copy-target");     // should reflect copied 70 hp / 50 energy

		ScavTrap another("Another-Scav");
		another = original;             // copy assignment (chains to ClapTrap::operator=)
		another.attack("assign-target");
	}

	std::cout << "\n===== TEST 10: polymorphism through a ClapTrap pointer =====\n" << std::endl;
	{
		ClapTrap* poly = new ScavTrap("PolyBot");
		poly->attack("a shadow"); // virtual attack() -> calls ScavTrap::attack, not ClapTrap::attack
		delete poly;              // virtual destructor -> ScavTrap dtor then ClapTrap dtor, no leak
	}

	std::cout << "\n===== End of tests =====\n" << std::endl;
	return (0);
}
