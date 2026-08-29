/* ************************************************************************** */
/*                                                                            */
/*   ClapTrap.cpp                                                           */
/*   Module 03 - Exercise 00 : "Aaaaand... OPEN!"                           */
/*                                                                            */
/* ************************************************************************** */

#include "ClapTrap.hpp"

/* ---------------------------------------------------------------------- */
/*  Default constructor                                                   */
/*  Not explicitly required by the subject, but part of the Orthodox      */
/*  Canonical Form, so every class should have one.                       */
/* ---------------------------------------------------------------------- */
ClapTrap::ClapTrap()
	: _name("Default"), _hitPoints(10), _energyPoints(10), _attackDamage(0)
{
	std::cout << "ClapTrap " << _name << " default constructor called" << std::endl;
}

/* ---------------------------------------------------------------------- */
/*  Parameterized constructor                                             */
/*  Name comes from the caller, the rest use the values from the subject. */
/*  Using a member initializer list instead of assigning in the body:     */
/*  it initializes each member directly, which is more efficient and is   */
/*  required for members like const/references (not the case here, but   */
/*  it's good habit).                                                     */
/* ---------------------------------------------------------------------- */
ClapTrap::ClapTrap(const std::string& name)
	: _name(name), _hitPoints(10), _energyPoints(10), _attackDamage(0)
{
	std::cout << "ClapTrap " << _name << " constructor called" << std::endl;
}

/* ---------------------------------------------------------------------- */
/*  Copy constructor                                                      */
/*  Called when a ClapTrap is built FROM another ClapTrap, e.g.:          */
/*      ClapTrap b(a);   or   ClapTrap b = a;                             */
/* ---------------------------------------------------------------------- */
ClapTrap::ClapTrap(const ClapTrap& other)
	: _name(other._name), _hitPoints(other._hitPoints),
	  _energyPoints(other._energyPoints), _attackDamage(other._attackDamage)
{
	std::cout << "ClapTrap " << _name << " copy constructor called" << std::endl;
}

/* ---------------------------------------------------------------------- */
/*  Copy assignment operator                                              */
/*  Called when an ALREADY EXISTING ClapTrap is assigned the contents     */
/*  of another one, e.g.:                                                 */
/*      a = b;   (both a and b already exist)                             */
/*  We return *this by reference so assignments can be chained:           */
/*      a = b = c;                                                        */
/* ---------------------------------------------------------------------- */
ClapTrap& ClapTrap::operator=(const ClapTrap& other)
{
	std::cout << "ClapTrap " << _name << " copy assignment operator called" << std::endl;
	if (this != &other)
	{
		_name = other._name;
		_hitPoints = other._hitPoints;
		_energyPoints = other._energyPoints;
		_attackDamage = other._attackDamage;
	}
	return (*this);
}

/* ---------------------------------------------------------------------- */
/*  Destructor                                                            */
/* ---------------------------------------------------------------------- */
ClapTrap::~ClapTrap()
{
	std::cout << "ClapTrap " << _name << " destructor called" << std::endl;
}

/* ---------------------------------------------------------------------- */
/*  attack()                                                              */
/*  Costs 1 energy point. Cannot act if hit points or energy points are 0.*/
/* ---------------------------------------------------------------------- */
void ClapTrap::attack(const std::string& target)
{
	if (_hitPoints == 0)
	{
		std::cout << "ClapTrap " << _name << " cannot attack " << target
		           << ", it has no hit points left!" << std::endl;
		return ;
	}
	if (_energyPoints == 0)
	{
		std::cout << "ClapTrap " << _name << " cannot attack " << target
		           << ", it has no energy points left!" << std::endl;
		return ;
	}
	_energyPoints--;
	std::cout << "ClapTrap " << _name << " attacks " << target
	           << ", causing " << _attackDamage << " points of damage!" << std::endl;
}

/* ---------------------------------------------------------------------- */
/*  takeDamage()                                                          */
/*  Does NOT cost energy (only attacking/repairing do).                   */
/*  Hit points are unsigned, so we must clamp instead of letting it       */
/*  underflow below 0 (which would wrap around to a huge number!).        */
/* ---------------------------------------------------------------------- */
void ClapTrap::takeDamage(unsigned int amount)
{
	if (_hitPoints == 0)
	{
		std::cout << "ClapTrap " << _name << " is already destroyed, it cannot take"
		           << " more damage!" << std::endl;
		return ;
	}
	if (amount >= _hitPoints)
		_hitPoints = 0;
	else
		_hitPoints -= amount;
	std::cout << "ClapTrap " << _name << " takes " << amount
	           << " points of damage! (" << _hitPoints << " hit points left)" << std::endl;
}

/* ---------------------------------------------------------------------- */
/*  beRepaired()                                                          */
/*  Costs 1 energy point. Cannot act if hit points or energy points are 0.*/
/* ---------------------------------------------------------------------- */
void ClapTrap::beRepaired(unsigned int amount)
{
	if (_hitPoints == 0)
	{
		std::cout << "ClapTrap " << _name << " cannot repair itself, it has no hit"
		           << " points left!" << std::endl;
		return ;
	}
	if (_energyPoints == 0)
	{
		std::cout << "ClapTrap " << _name << " cannot repair itself, it has no"
		           << " energy points left!" << std::endl;
		return ;
	}
	_energyPoints--;
	_hitPoints += amount;
	std::cout << "ClapTrap " << _name << " repairs itself for " << amount
	           << " hit points! (" << _hitPoints << " hit points now)" << std::endl;
}
