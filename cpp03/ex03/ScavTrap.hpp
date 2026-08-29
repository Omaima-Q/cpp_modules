/* ************************************************************************** */
/*                                                                            */
/*   ScavTrap.hpp                                                           */
/*   Module 03 - Exercise 01 : "Serena, my love!"                           */
/*   Updated in Exercise 03 to inherit VIRTUALLY from ClapTrap so that      */
/*   DiamondTrap (which inherits from both ScavTrap and FragTrap) ends up   */
/*   with a single shared ClapTrap sub-object instead of two.               */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCAVTRAP_HPP
# define SCAVTRAP_HPP

# include "ClapTrap.hpp"

class ScavTrap : virtual public ClapTrap
{
	public:
		ScavTrap();
		ScavTrap(const std::string& name);
		ScavTrap(const ScavTrap& other);
		ScavTrap& operator=(const ScavTrap& other);
		~ScavTrap();

		void attack(const std::string& target); // overrides ClapTrap::attack
		void guardGate();                        // ScavTrap-only ability
};

#endif
