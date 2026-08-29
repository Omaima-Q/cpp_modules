/* ************************************************************************** */
/*                                                                            */
/*   FragTrap.hpp                                                           */
/*   Module 03 - Exercise 02 : "Repetitive work"                            */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRAGTRAP_HPP
# define FRAGTRAP_HPP

# include "ClapTrap.hpp"

/* FragTrap IS-A ClapTrap, structurally identical in shape to ScavTrap:    */
/* same five OCF members, own construction/destruction messages, own stat  */
/* values, and one extra ability. Only the numbers and the flavor text     */
/* differ - the pattern is the point of this exercise.                     */
class FragTrap : public ClapTrap
{
	public:
		FragTrap();
		FragTrap(const std::string& name);
		FragTrap(const FragTrap& other);
		FragTrap& operator=(const FragTrap& other);
		~FragTrap();

		void highFivesGuys(void); // FragTrap-only ability
};

#endif
