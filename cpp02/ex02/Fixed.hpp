#ifndef FIXED_HPP
# define FIXED_HPP

# include <iostream>

class Fixed
{
	public:
		Fixed( void );                            // default constructor
		Fixed( const int value );                 // int constructor: converts to fixed-point
		Fixed( const float value );               // float constructor: converts to fixed-point
		Fixed( const Fixed& source );             // copy constructor: builds *this from "source"
		Fixed& operator=( const Fixed& source );  // copy assignment: copies "source" into *this
		~Fixed( void );                           // destructor

		int		getRawBits( void ) const;     // returns the raw internal integer
		void	setRawBits( int const raw );  // sets the raw internal integer directly

		float	toFloat( void ) const; // converts the fixed-point value back to a float
		int		toInt( void ) const;   // converts the fixed-point value back to an int

		// comparisons: *this is the left-hand operand, "rhs" is the right-hand operand
		// e.g. for "a > b", *this refers to a and rhs refers to b
		bool	operator>( const Fixed& rhs ) const;
		bool	operator<( const Fixed& rhs ) const;
		bool	operator>=( const Fixed& rhs ) const;
		bool	operator<=( const Fixed& rhs ) const;
		bool	operator==( const Fixed& rhs ) const;
		bool	operator!=( const Fixed& rhs ) const;

		// arithmetic: same idea, *this is the left-hand operand, "rhs" is the right-hand one
		// each returns a brand-new Fixed, both operands are left untouched
		Fixed	operator+( const Fixed& rhs ) const;
		Fixed	operator-( const Fixed& rhs ) const;
		Fixed	operator*( const Fixed& rhs ) const;
		Fixed	operator/( const Fixed& rhs ) const;

		Fixed&	operator++( void );    // pre-increment: ++a, modifies and returns *this
		Fixed	operator++( int );     // post-increment: a++, returns the old value
		Fixed&	operator--( void );    // pre-decrement: --a, modifies and returns *this
		Fixed	operator--( int );     // post-decrement: a--, returns the old value

		// static min/max, overloaded for mutable and const references
		static Fixed&		min( Fixed& a, Fixed& b );
		static const Fixed&	min( const Fixed& a, const Fixed& b );
		static Fixed&		max( Fixed& a, Fixed& b );
		static const Fixed&	max( const Fixed& a, const Fixed& b );

	private:
		int						_value;    // raw fixed-point value: real value * 2^_fracBits
		static const int		_fracBits; // number of bits reserved for the fractional part
};

// lets us do "std::cout << myFixed" by printing its float representation
std::ostream&	operator<<( std::ostream& out, const Fixed& fixed );

#endif
