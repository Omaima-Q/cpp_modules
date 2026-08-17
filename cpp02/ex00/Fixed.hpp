#ifndef FIXED_HPP
# define FIXED_HPP

class Fixed
{
	public:
		Fixed( void );                            // default constructor
		Fixed( const Fixed& source );             // copy constructor: builds *this from "source"
		Fixed& operator=( const Fixed& source );  // copy assignment: copies "source" into *this
		~Fixed( void );                           // destructor

		int		getRawBits( void ) const;  // returns the raw internal integer
		void	setRawBits( int const raw ); // sets the raw internal integer directly

	private:
		int						_value;    // raw fixed-point value (plain int for now)
		static const int		_fracBits; // number of bits reserved for the fractional part
};

#endif
