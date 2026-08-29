/* ************************************************************************** */
/*                                                                            */
/*   main.cpp                                                               */
/*   Module 03 - ex00 (ClapTrap) + ex01 (ScavTrap) + ex02 (FragTrap)        */
/*                                                                            */
/* ************************************************************************** */

#include "ClapTrap.hpp"
#include "ScavTrap.hpp"
#include "FragTrap.hpp"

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

	std::cout << "\n===== TEST 5: ClapTrap copy constructor and copy assignment =====\n" << std::endl;
	{
		ClapTrap original("Original");
		original.takeDamage(4);

		ClapTrap copy(original);
		copy.attack("copy-target");

		ClapTrap another("Another");
		another = original;
		another.attack("assign-target");
	}

	std::cout << "\n===== TEST 6: ScavTrap construction/destruction CHAINING =====\n" << std::endl;
	{
		ScavTrap serena("Serena");
		(void)serena;
	}

	std::cout << "\n===== TEST 7: ScavTrap stats differ from ClapTrap =====\n" << std::endl;
	{
		ScavTrap serena("Serena");
		serena.attack("a rival robot");
		serena.guardGate();
	}

	std::cout << "\n===== TEST 8: ScavTrap energy/hit point limits =====\n" << std::endl;
	{
		ScavTrap serena("Serena-2");
		serena.takeDamage(150);
		serena.attack("anything");
		serena.guardGate();
	}

	std::cout << "\n===== TEST 9: ScavTrap copy constructor / assignment =====\n" << std::endl;
	{
		ScavTrap original("Original-Scav");
		original.takeDamage(30);

		ScavTrap copy(original);
		copy.attack("copy-target");

		ScavTrap another("Another-Scav");
		another = original;
		another.attack("assign-target");
	}

	std::cout << "\n===== TEST 10: polymorphism through a ClapTrap pointer (ScavTrap) =====\n" << std::endl;
	{
		ClapTrap* poly = new ScavTrap("PolyBot");
		poly->attack("a shadow");
		delete poly;
	}

	std::cout << "\n===== TEST 11: FragTrap construction/destruction CHAINING =====\n" << std::endl;
	std::cout << "same shape as ScavTrap's chain: ClapTrap ctor, then FragTrap ctor;\n"
	              "then in reverse: FragTrap dtor, then ClapTrap dtor.\n" << std::endl;
	{
		FragTrap frag("Frag-1");
		(void)frag;
	}

	std::cout << "\n===== TEST 12: FragTrap stats (100 hp / 100 energy / 30 dmg) + highFivesGuys =====\n" << std::endl;
	{
		FragTrap frag("Frag-2");
		frag.attack("a rival robot");  // inherited ClapTrap::attack, uses FragTrap's 30 damage
		frag.highFivesGuys();
	}

	std::cout << "\n===== TEST 13: FragTrap energy/hit point limits (inherited logic) =====\n" << std::endl;
	{
		FragTrap frag("Frag-3");
		for (int i = 0; i < 101; i++) // FragTrap has 100 energy: 101st attack must fail
			frag.attack("a training dummy");
		frag.highFivesGuys(); // no restriction, always works
	}

	std::cout << "\n===== TEST 14: FragTrap copy constructor / assignment =====\n" << std::endl;
	{
		FragTrap original("Original-Frag");
		original.takeDamage(40);

		FragTrap copy(original);
		copy.attack("copy-target");

		FragTrap another("Another-Frag");
		another = original;
		another.attack("assign-target");
	}

	std::cout << "\n===== TEST 15: polymorphism through a ClapTrap pointer (FragTrap) =====\n" << std::endl;
	{
		ClapTrap* poly = new FragTrap("PolyFrag");
		poly->attack("a shadow"); // still ClapTrap::attack (FragTrap doesn't override it),
		                          // but uses FragTrap's inherited _attackDamage = 30
		delete poly;              // virtual destructor -> FragTrap dtor then ClapTrap dtor
	}

	std::cout << "\n===== End of tests =====\n" << std::endl;
	return (0);
}
