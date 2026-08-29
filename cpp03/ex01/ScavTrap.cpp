/* ************************************************************************** */
/*                                                                            */
/*   ScavTrap.cpp                                                           */
/*   Module 03 - Exercise 01 : "Serena, my love!"                           */
/*                                                                            */
/* ************************************************************************** */

#include "ScavTrap.hpp"

/* ---------------------------------------------------------------------- */
/*  Default constructor                                                   */
/*  ": ClapTrap()" explicitly calls the BASE class default constructor    */
/*  first (it would run automatically even if we omitted it here). Its    */
/*  body then overwrites the stats with ScavTrap's own values.            */
/* ---------------------------------------------------------------------- */
ScavTrap::ScavTrap() : ClapTrap()
{
	_hitPoints = 100;
	_energyPoints = 50;
	_attackDamage = 20;
	std::cout << "ScavTrap " << _name << " default constructor called" << std::endl;
}

/* ---------------------------------------------------------------------- */
/*  Parameterized constructor                                             */
/*  ": ClapTrap(name)" chains to the base constructor so _name is set     */
/*  ONCE, at the base level. That ClapTrap constructor runs to completion */
/*  (prints its own message) BEFORE this constructor's body even starts.  */
/* ---------------------------------------------------------------------- */
ScavTrap::ScavTrap(const std::string& name) : ClapTrap(name)
{
	_hitPoints = 100;
	_energyPoints = 50;
	_attackDamage = 20;
	std::cout << "ScavTrap " << _name << " constructor called" << std::endl;
}

/* ---------------------------------------------------------------------- */
/*  Copy constructor                                                      */
/*  Chains to ClapTrap's copy constructor, which copies all the inherited */
/*  attributes in one shot.                                                */
/* ---------------------------------------------------------------------- */
ScavTrap::ScavTrap(const ScavTrap& other) : ClapTrap(other)
{
	std::cout << "ScavTrap " << _name << " copy constructor called" << std::endl;
}

/* ---------------------------------------------------------------------- */
/*  Copy assignment operator                                              */
/*  Delegates to ClapTrap::operator= to copy the inherited attributes,    */
/*  ScavTrap has no attributes of its own to copy on top of that.         */
/* ---------------------------------------------------------------------- */
ScavTrap& ScavTrap::operator=(const ScavTrap& other)
{
	std::cout << "ScavTrap " << _name << " copy assignment operator called" << std::endl;
	if (this != &other)
		ClapTrap::operator=(other);
	return (*this);
}

/* ---------------------------------------------------------------------- */
/*  Destructor                                                            */
/*  Only ScavTrap's own message prints here. ClapTrap's destructor runs   */
/*  automatically right after this one finishes (reverse of construction).*/
/* ---------------------------------------------------------------------- */
ScavTrap::~ScavTrap()
{
	std::cout << "ScavTrap " << _name << " destructor called" << std::endl;
}

/* ---------------------------------------------------------------------- */
/*  attack() - overridden with ScavTrap's own message and damage value    */
/*  (inherited _attackDamage is 20 instead of ClapTrap's 0).              */
/* ---------------------------------------------------------------------- */
void ScavTrap::attack(const std::string& target)
{
	if (_hitPoints == 0)
	{
		std::cout << "ScavTrap " << _name << " cannot attack " << target
		           << ", it has no hit points left!" << std::endl;
		return ;
	}
	if (_energyPoints == 0)
	{
		std::cout << "ScavTrap " << _name << " cannot attack " << target
		           << ", it has no energy points left!" << std::endl;
		return ;
	}
	_energyPoints--;
	std::cout << "ScavTrap " << _name << " attacks " << target
	           << " with a viciously plaid attack, causing " << _attackDamage
	           << " points of damage!" << std::endl;
}

/* ---------------------------------------------------------------------- */
/*  guardGate() - ScavTrap-only ability, nothing to override here.        */
/* ---------------------------------------------------------------------- */
void ScavTrap::guardGate()
{
	std::cout << "ScavTrap " << _name << " is now in Gate keeper mode!" << std::endl;
}
