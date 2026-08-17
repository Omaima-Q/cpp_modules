#include "Point.hpp"

Point::Point( void ) : _x( 0 ), _y( 0 )
{
}

Point::Point( const float x, const float y ) : _x( x ), _y( y )
{
}

Point::Point( const Point& other ) : _x( other._x ), _y( other._y )
{
}

/*
** _x and _y are const, so they cannot be reassigned once the object is
** constructed. The subject still requires the Orthodox Canonical Form,
** so this overload exists to satisfy that, but there is nothing to do
** here since the point's coordinates can never change after creation.
*/
Point& Point::operator=( const Point& other )
{
	( void )other;
	return ( *this );
}

Point::~Point( void )
{
}

Fixed	Point::getX( void ) const
{
	return ( this->_x );
}

Fixed	Point::getY( void ) const
{
	return ( this->_y );
}
