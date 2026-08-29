/* ************************************************************************** */
/*                                                                            */
/*   ClapTrap.hpp                                                           */
/*   Module 03 - Exercise 00 : "Aaaaand... OPEN!"                           */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLAPTRAP_HPP
# define CLAPTRAP_HPP

# include <string>
# include <iostream>

class ClapTrap
{
	protected:
		/* protected (not private) so derived classes like ScavTrap/FragTrap */
		/* can read AND write these directly in their own constructors.      */
		std::string		_name;
		unsigned int	_hitPoints;
		unsigned int	_energyPoints;
		unsigned int	_attackDamage;

	public:
		/* ---- Orthodox Canonical Form ---- */
		ClapTrap();                                   // default constructor
		ClapTrap(const std::string& name);            // parameterized constructor
		ClapTrap(const ClapTrap& other);               // copy constructor
		ClapTrap& operator=(const ClapTrap& other);    // copy assignment operator
		virtual ~ClapTrap();                           // destructor (virtual, see notes)

		/* ---- Member functions ---- */
		virtual void attack(const std::string& target);
		void takeDamage(unsigned int amount);
		void beRepaired(unsigned int amount);
};

#endif
