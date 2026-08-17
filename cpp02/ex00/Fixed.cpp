#include "Fixed.hpp"
#include <iostream>

// static member: defined once here, shared by every Fixed instance
const int Fixed::_fracBits = 8;

// default constructor: builds a Fixed with value 0
Fixed::Fixed( void ) : _value( 0 )
{
	std::cout << "Default constructor called" << std::endl;
}

// copy constructor: "source" is the existing object being copied,
// *this is the brand-new object under construction
// delegates to operator= so the copy logic only lives in one place
Fixed::Fixed( const Fixed& source )
{
	std::cout << "Copy constructor called" << std::endl;
	*this = source;
}

// copy assignment operator: copies "source" into *this (the object operator= was called on)
Fixed& Fixed::operator=( const Fixed& source )
{
	std::cout << "Copy assignment operator called" << std::endl;
	// guard against self-assignment (e.g. a = a), where &source would equal this
	if ( this != &source )
		this->_value = source.getRawBits();
	return ( *this );
}

// destructor: nothing to release here, just traces when the object dies
Fixed::~Fixed( void )
{
	std::cout << "Destructor called" << std::endl;
}

// returns the raw internal integer value
int	Fixed::getRawBits( void ) const
{
	std::cout << "getRawBits member function called" << std::endl;
	return ( this->_value );
}

// overwrites the raw internal integer value directly
void	Fixed::setRawBits( int const raw )
{
	this->_value = raw;
}
