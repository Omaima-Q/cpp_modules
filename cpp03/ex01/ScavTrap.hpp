/* ************************************************************************** */
/*                                                                            */
/*   ScavTrap.hpp                                                           */
/*   Module 03 - Exercise 01 : "Serena, my love!"                           */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCAVTRAP_HPP
# define SCAVTRAP_HPP

# include "ClapTrap.hpp"

/* ScavTrap IS-A ClapTrap: public inheritance. It gets every protected     */
/* attribute and public method of ClapTrap "for free", then adds its own   */
/* constructors/destructor (different messages), overrides attack(), and   */
/* adds guardGate().                                                       */
class ScavTrap : public ClapTrap
{
	public:
		/* ---- Orthodox Canonical Form ---- */
		ScavTrap();
		ScavTrap(const std::string& name);
		ScavTrap(const ScavTrap& other);
		ScavTrap& operator=(const ScavTrap& other);
		~ScavTrap();

		/* ---- Member functions ---- */
		void attack(const std::string& target); // overrides ClapTrap::attack
		void guardGate();                        // ScavTrap-only ability
};

#endif
