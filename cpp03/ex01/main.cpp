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

	std::cout << "\n===== TEST 6: ScavTrap construction/destruction CHAINING =====\n" << std::endl;
	std::cout << "watch the order: ClapTrap ctor THEN ScavTrap ctor on the way in,\n"
	              "ScavTrap dtor THEN ClapTrap dtor on the way out.\n" << std::endl;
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

	std::cout << "\n===== TEST 8: ScavTrap energy/hit point limits (inherited logic) =====\n" << std::endl;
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

	std::cout << "\n===== TEST 10: polymorphism through a ClapTrap pointer =====\n" << std::endl;
	{
		ClapTrap* poly = new ScavTrap("PolyBot");
		poly->attack("a shadow"); 
		delete poly;
	}

	std::cout << "\n===== End of tests =====\n" << std::endl;
	return (0);
}
