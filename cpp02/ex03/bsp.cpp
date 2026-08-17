#include "Point.hpp"
#include "Fixed.hpp"

/*
** Signed area of the triangle (p1, p2, p3), scaled by 2.
** Sign tells us which side of the line (p1 -> p2) the point p3 is on.
*/
static Fixed	crossProduct( Point const p1, Point const p2, Point const p3 )
{
	Fixed	ax = p2.getX() - p1.getX();
	Fixed	ay = p2.getY() - p1.getY();
	Fixed	bx = p3.getX() - p1.getX();
	Fixed	by = p3.getY() - p1.getY();

	return ( ax * by - ay * bx );
}

bool	bsp( Point const a, Point const b, Point const c, Point const point )
{
	Fixed	zero( 0 );
	Fixed	d1 = crossProduct( a, b, point );
	Fixed	d2 = crossProduct( b, c, point );
	Fixed	d3 = crossProduct( c, a, point );

	if ( d1 == zero || d2 == zero || d3 == zero )
		return ( false );

	bool	hasNeg = ( d1 < zero ) || ( d2 < zero ) || ( d3 < zero );
	bool	hasPos = ( d1 > zero ) || ( d2 > zero ) || ( d3 > zero );

	return ( !( hasNeg && hasPos ) );
}
