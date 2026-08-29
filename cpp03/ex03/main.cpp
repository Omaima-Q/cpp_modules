/* ************************************************************************** */
/*                                                                            */
/*   main.cpp                                                               */
/*   Module 03 - ex00 (ClapTrap) + ex01 (ScavTrap) + ex02 (FragTrap)        */
/*                + ex03 (DiamondTrap)                                      */
/*                                                                            */
/* ************************************************************************** */

#include "ClapTrap.hpp"
#include "ScavTrap.hpp"
#include "FragTrap.hpp"
#include "DiamondTrap.hpp"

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
	{
		FragTrap frag("Frag-1");
		(void)frag;
	}

	std::cout << "\n===== TEST 12: FragTrap stats (100 hp / 100 energy / 30 dmg) + highFivesGuys =====\n" << std::endl;
	{
		FragTrap frag("Frag-2");
		frag.attack("a rival robot");
		frag.highFivesGuys();
	}

	std::cout << "\n===== TEST 13: FragTrap copy constructor / assignment =====\n" << std::endl;
	{
		FragTrap original("Original-Frag");
		original.takeDamage(40);

		FragTrap copy(original);
		copy.attack("copy-target");

		FragTrap another("Another-Frag");
		another = original;
		another.attack("assign-target");
	}

	std::cout << "\n===== TEST 14: polymorphism through a ClapTrap pointer (FragTrap) =====\n" << std::endl;
	{
		ClapTrap* poly = new FragTrap("PolyFrag");
		poly->attack("a shadow");
		delete poly;
	}

	std::cout << "\n===== TEST 15: DiamondTrap construction/destruction CHAINING =====\n" << std::endl;
	std::cout << "expect: ClapTrap ctor ONCE, then FragTrap ctor, then ScavTrap ctor,\n"
	              "then DiamondTrap ctor. Destruction is the exact reverse.\n" << std::endl;
	{
		DiamondTrap dt("Dima");
		(void)dt;
	}

	std::cout << "\n===== TEST 16: single shared ClapTrap sub-object (\"the trick\") =====\n" << std::endl;
	{
		DiamondTrap dt("Dima-2");
		ClapTrap* viaFrag = static_cast<FragTrap*>(&dt);
		ClapTrap* viaScav = static_cast<ScavTrap*>(&dt);
		std::cout << "ClapTrap sub-object address via FragTrap path: " << viaFrag << std::endl;
		std::cout << "ClapTrap sub-object address via ScavTrap path: " << viaScav << std::endl;
		if (viaFrag == viaScav)
			std::cout << "-> SAME address: only one ClapTrap was ever constructed." << std::endl;
		else
			std::cout << "-> DIFFERENT addresses: something is wrong, ClapTrap got duplicated!" << std::endl;
	}

	std::cout << "\n===== TEST 17: whoAmI() and the shadowed _name =====\n" << std::endl;
	{
		DiamondTrap dt("Dima-3");
		dt.whoAmI(); // should print "Dima-3" (own name) AND "Dima-3_clap_name" (ClapTrap's)
	}

	std::cout << "\n===== TEST 18: DiamondTrap::attack() resolves to ScavTrap's version =====\n" << std::endl;
	{
		DiamondTrap dt("Dima-4");
		dt.attack("a rival robot"); // must read "viciously plaid attack" (ScavTrap's phrasing)
		dt.guardGate();             // inherited from ScavTrap
		dt.highFivesGuys();         // inherited from FragTrap
	}

	std::cout << "\n===== TEST 19: DiamondTrap hit points / energy / damage values =====\n" << std::endl;
	std::cout << "expect: 100 hit points (FragTrap), 50 energy (ScavTrap), 30 damage (FragTrap)\n" << std::endl;
	{
		DiamondTrap dt("Dima-5");
		dt.takeDamage(150); // 100 hp -> clamps to 0, proving hit points came from FragTrap (100)
		dt.attack("anything"); // should still refuse due to hit points, proving shared state
	}

	std::cout << "\n===== TEST 20: DiamondTrap copy constructor / assignment =====\n" << std::endl;
	{
		DiamondTrap original("Original-Dia");
		original.takeDamage(20);

		DiamondTrap copy(original);
		copy.whoAmI();
		copy.attack("copy-target");

		DiamondTrap another("Another-Dia");
		another = original;
		another.whoAmI();
		another.attack("assign-target");
	}

	std::cout << "\n===== TEST 21: polymorphism through a ClapTrap pointer (DiamondTrap) =====\n" << std::endl;
	{
		ClapTrap* poly = new DiamondTrap("PolyDiamond");
		poly->attack("a shadow"); // virtual dispatch -> DiamondTrap::attack -> ScavTrap::attack
		delete poly;              // virtual destructor chains through all four classes
	}

	std::cout << "\n===== End of tests =====\n" << std::endl;
	return (0);
}
