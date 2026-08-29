/* ************************************************************************** */
/*                                                                            */
/*   FragTrap.hpp                                                           */
/*   Module 03 - Exercise 02 : "Repetitive work"                            */
/*   Updated in Exercise 03 to inherit VIRTUALLY from ClapTrap - same       */
/*   reason as ScavTrap (see ScavTrap.hpp).                                 */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRAGTRAP_HPP
# define FRAGTRAP_HPP

# include "ClapTrap.hpp"

class FragTrap : virtual public ClapTrap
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
