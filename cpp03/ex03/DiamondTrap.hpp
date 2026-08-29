/* ************************************************************************** */
/*                                                                            */
/*   DiamondTrap.hpp                                                        */
/*   Module 03 - Exercise 03 : "Now it's weird!"                            */
/*                                                                            */
/* ************************************************************************** */

#ifndef DIAMONDTRAP_HPP
# define DIAMONDTRAP_HPP

# include "FragTrap.hpp"
# include "ScavTrap.hpp"

/*                       ClapTrap                                          */
/*                      /         \                                       */
/*               FragTrap          ScavTrap                                */
/*                      \         /                                       */
/*                     DiamondTrap                                        */
/*                                                                            */
/* Both FragTrap and ScavTrap inherit VIRTUALLY from ClapTrap (see their    */
/* headers), so DiamondTrap ends up with exactly ONE ClapTrap sub-object,   */
/* not two. That's "the trick" the subject mentions.                        */
class DiamondTrap : public FragTrap, public ScavTrap
{
	private:
		/* Deliberately the SAME identifier as ClapTrap's protected _name. */
		/* This shadows ClapTrap::_name inside DiamondTrap's own scope -   */
		/* required by the subject. Inside DiamondTrap, plain "_name"      */
		/* means THIS member; reaching ClapTrap's requires "ClapTrap::_name" */
		std::string _name;

	public:
		DiamondTrap();
		DiamondTrap(const std::string& name);
		DiamondTrap(const DiamondTrap& other);
		DiamondTrap& operator=(const DiamondTrap& other);
		~DiamondTrap();

		void whoAmI();

		/* attack() exists on two different paths to DiamondTrap: through  */
		/* FragTrap (which never overrides it, so it's really             */
		/* ClapTrap::attack) and through ScavTrap (which does override     */
		/* it). Plain "attack()" is therefore ambiguous - we redeclare it   */
		/* here and forward explicitly to ScavTrap::attack, as required.   */
		void attack(const std::string& target);
};

#endif
