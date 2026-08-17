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

	private:
		int						_value;    // raw fixed-point value: real value * 2^_fracBits
		static const int		_fracBits; // number of bits reserved for the fractional part
};

// lets us do "std::cout << myFixed" by printing its float representation
std::ostream&	operator<<( std::ostream& out, const Fixed& fixed );

#endif
