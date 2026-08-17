#include "Fixed.hpp"
#include <iostream>

int	main( void )
{
	Fixed a;                                      // default constructor -> 0
	Fixed const b( Fixed( 5.05f ) * Fixed( 2 ) );  // two temporaries multiplied via operator*

	std::cout << a << std::endl;   // 0
	std::cout << ++a << std::endl; // pre-increment: a becomes smallest step above 0, prints new value
	std::cout << a << std::endl;   // same value again, unchanged
	std::cout << a++ << std::endl; // post-increment: prints value before the bump, then increments
	std::cout << a << std::endl;   // shows the incremented value
	std::cout << b << std::endl;   // 5.05 * 2 = 10.1(ish)
	std::cout << Fixed::max( a, b ) << std::endl; // the larger of a and b
	return ( 0 );
}
