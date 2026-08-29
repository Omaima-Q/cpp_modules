/* ************************************************************************** */
/*                                                                            */
/*   ScavTrap.hpp                                                           */
/*   Module 03 - Exercise 01 : "Serena, my love!"                           */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCAVTRAP_HPP
# define SCAVTRAP_HPP

# include "ClapTrap.hpp"

class ScavTrap : public ClapTrap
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
