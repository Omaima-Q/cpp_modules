#include "Fixed.hpp"
#include <iostream>

int	main( void )
{
	Fixed a;      // default constructor
	Fixed b( a ); // copy constructor (built from a)
	Fixed c;      // default constructor

	c = b;        // copy assignment operator (c already exists)

	std::cout << a.getRawBits() << std::endl;
	std::cout << b.getRawBits() << std::endl;
	std::cout << c.getRawBits() << std::endl;

	return ( 0 );
}
