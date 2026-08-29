/* ************************************************************************** */
/*                                                                            */
/*   DiamondTrap.cpp                                                        */
/*   Module 03 - Exercise 03 : "Now it's weird!"                            */
/*                                                                            */
/* ************************************************************************** */

#include "DiamondTrap.hpp"

/* ---------------------------------------------------------------------- */
/*  Because ClapTrap is a VIRTUAL base, only the MOST-DERIVED class        */
/*  (DiamondTrap) is responsible for constructing it - the ": ClapTrap(...)"*/
/*  written inside FragTrap's and ScavTrap's own constructors is silently  */
/*  ignored when they are built as part of a DiamondTrap. So we must       */
/*  initialize ClapTrap ourselves, right here.                             */
/*                                                                          */
/*  FragTrap(name) and ScavTrap(name) still run their FULL constructor      */
/*  bodies though (their virtual-base init is skipped, but the rest of      */
/*  their constructor is not) - which means both of them overwrite          */
/*  _hitPoints/_energyPoints/_attackDamage with their own values, one       */
/*  after the other, in declaration order (FragTrap first, then ScavTrap,  */
/*  because that's the order in "class DiamondTrap : public FragTrap,       */
/*  public ScavTrap"). Rather than rely on that ordering, we set the        */
/*  three stats explicitly afterwards so the final values are always        */
/*  correct regardless: hit points from FragTrap, energy points from        */
/*  ScavTrap, attack damage from FragTrap.                                  */
/* ---------------------------------------------------------------------- */

DiamondTrap::DiamondTrap()
	: ClapTrap("Default_clap_name"), FragTrap(), ScavTrap(), _name("Default")
{
	_hitPoints = 100;    // FragTrap's hit points
	_energyPoints = 50;  // ScavTrap's energy points
	_attackDamage = 30;  // FragTrap's attack damage
	std::cout << "DiamondTrap " << _name << " default constructor called" << std::endl;
}

DiamondTrap::DiamondTrap(const std::string& name)
	: ClapTrap(name + "_clap_name"), FragTrap(name), ScavTrap(name), _name(name)
{
	_hitPoints = 100;    // FragTrap's hit points
	_energyPoints = 50;  // ScavTrap's energy points
	_attackDamage = 30;  // FragTrap's attack damage
	std::cout << "DiamondTrap " << _name << " constructor called" << std::endl;
}

DiamondTrap::DiamondTrap(const DiamondTrap& other)
	: ClapTrap(other), FragTrap(other), ScavTrap(other), _name(other._name)
{
	std::cout << "DiamondTrap " << _name << " copy constructor called" << std::endl;
}

DiamondTrap& DiamondTrap::operator=(const DiamondTrap& other)
{
	std::cout << "DiamondTrap " << _name << " copy assignment operator called" << std::endl;
	if (this != &other)
	{
		/* Chains through both parents (each of which chains to           */
		/* ClapTrap::operator= itself) so the shared ClapTrap part gets    */
		/* copied, then copies DiamondTrap's own _name last.               */
		FragTrap::operator=(other);
		ScavTrap::operator=(other);
		_name = other._name;
	}
	return (*this);
}

DiamondTrap::~DiamondTrap()
{
	std::cout << "DiamondTrap " << _name << " destructor called" << std::endl;
}

/* whoAmI() has to reach TWO different "_name" members: its own private    */
/* one (plain "_name") and the one it shadows in ClapTrap (qualified        */
/* "ClapTrap::_name" - unambiguous because there is only ONE ClapTrap       */
/* sub-object thanks to virtual inheritance).                              */
void DiamondTrap::whoAmI()
{
	std::cout << "I am DiamondTrap " << _name
	           << ", my ClapTrap name is " << ClapTrap::_name << std::endl;
}

/* Explicitly resolves the FragTrap-path-vs-ScavTrap-path ambiguity by      */
/* forwarding to ScavTrap's attack(), as required by the subject.          */
void DiamondTrap::attack(const std::string& target)
{
	ScavTrap::attack(target);
}
