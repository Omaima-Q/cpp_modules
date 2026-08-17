#include "Fixed.hpp"
#include <cmath>

// static member: shared by every Fixed instance, 8 bits store the fractional part
const int Fixed::_fracBits = 8;

// default constructor: builds a Fixed with value 0
Fixed::Fixed( void ) : _value( 0 )
{
	std::cout << "Default constructor called" << std::endl;
}

// int constructor: an int has no fractional part, so just shift it into place
// (equivalent to value * 2^_fracBits)
Fixed::Fixed( const int value )
{
	std::cout << "Int constructor called" << std::endl;
	this->_value = value * ( 1 << this->_fracBits );
}

// float constructor: scale by 2^_fracBits and round to the nearest int,
// since _value must stay an integer
Fixed::Fixed( const float value )
{
	std::cout << "Float constructor called" << std::endl;
	this->_value = roundf( value * ( 1 << this->_fracBits ) );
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

// returns the raw internal integer value (the scaled representation)
int	Fixed::getRawBits( void ) const
{
	return ( this->_value );
}

// overwrites the raw internal integer value directly
void	Fixed::setRawBits( int const raw )
{
	this->_value = raw;
}

// converts back to a human-readable float: undo the 2^_fracBits scaling
float	Fixed::toFloat( void ) const
{
	return ( static_cast<float>( this->_value ) / ( 1 << this->_fracBits ) );
}

// converts back to an int: drop the fractional bits by shifting right
int	Fixed::toInt( void ) const
{
	return ( this->_value >> this->_fracBits );
}

// comparisons work directly on the raw integers: same scale, so ordering is preserved.
// *this._value is the left-hand operand, rhs._value is the right-hand operand
bool	Fixed::operator>( const Fixed& rhs ) const
{
	return ( this->_value > rhs._value );
}

bool	Fixed::operator<( const Fixed& rhs ) const
{
	return ( this->_value < rhs._value );
}

bool	Fixed::operator>=( const Fixed& rhs ) const
{
	return ( this->_value >= rhs._value );
}

bool	Fixed::operator<=( const Fixed& rhs ) const
{
	return ( this->_value <= rhs._value );
}

bool	Fixed::operator==( const Fixed& rhs ) const
{
	return ( this->_value == rhs._value );
}

bool	Fixed::operator!=( const Fixed& rhs ) const
{
	return ( this->_value != rhs._value );
}

// +/- operate on raw integers directly: adding/subtracting two same-scale
// fixed-point values is just integer addition/subtraction
Fixed	Fixed::operator+( const Fixed& rhs ) const
{
	Fixed	result;

	result.setRawBits( this->_value + rhs._value );
	return ( result );
}

Fixed	Fixed::operator-( const Fixed& rhs ) const
{
	Fixed	result;

	result.setRawBits( this->_value - rhs._value );
	return ( result );
}

// */÷ go through float conversion: multiplying/dividing raw integers directly
// would double/cancel the scaling factor, so it's simpler to convert, compute, convert back
Fixed	Fixed::operator*( const Fixed& rhs ) const
{
	return ( Fixed( this->toFloat() * rhs.toFloat() ) );
}

Fixed	Fixed::operator/( const Fixed& rhs ) const
{
	return ( Fixed( this->toFloat() / rhs.toFloat() ) );
}

// pre-increment: bump the raw value by 1 (the smallest representable step) and return *this
Fixed&	Fixed::operator++( void )
{
	this->_value += 1;
	return ( *this );
}

// post-increment: save the value before incrementing, return that saved copy
Fixed	Fixed::operator++( int )
{
	Fixed	temp( *this );

	this->_value += 1;
	return ( temp );
}

// pre-decrement: subtract 1 from the raw value and return *this
Fixed&	Fixed::operator--( void )
{
	this->_value -= 1;
	return ( *this );
}

// post-decrement: save the value before decrementing, return that saved copy
Fixed	Fixed::operator--( int )
{
	Fixed	temp( *this );

	this->_value -= 1;
	return ( temp );
}

// mutable overloads: return a reference to the smaller/larger of the two originals
Fixed&	Fixed::min( Fixed& a, Fixed& b )
{
	return ( a < b ? a : b );
}

// const overloads: same logic, usable when a/b are const references
const Fixed&	Fixed::min( const Fixed& a, const Fixed& b )
{
	return ( a < b ? a : b );
}

Fixed&	Fixed::max( Fixed& a, Fixed& b )
{
	return ( a > b ? a : b );
}

const Fixed&	Fixed::max( const Fixed& a, const Fixed& b )
{
	return ( a > b ? a : b );
}

// allows "std::cout << fixed" by printing its float representation
std::ostream&	operator<<( std::ostream& out, const Fixed& fixed )
{
	out << fixed.toFloat();
	return ( out );
}
