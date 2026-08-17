#include "Point.hpp"
#include <iostream>

bool	bsp( Point const a, Point const b, Point const c, Point const point );

static void	test( char const *label, bool result, bool expected )
{
	std::cout << label << ": " << ( result ? "true" : "false" )
		<< " (expected " << ( expected ? "true" : "false" ) << ") -> "
		<< ( result == expected ? "OK" : "FAIL" ) << std::endl;
}

int	main( void )
{
	Point const a( 0.0f, 0.0f );
	Point const b( 4.0f, 0.0f );
	Point const c( 0.0f, 4.0f );

	Point const inside( 1.0f, 1.0f );
	Point const outside( 5.0f, 5.0f );
	Point const onEdge( 2.0f, 0.0f );
	Point const onVertex( 0.0f, 0.0f );
	Point const justOutside( -0.01f, -0.01f );
	Point const nearVertexInside( 0.1f, 0.1f );

	test( "point clearly inside", bsp( a, b, c, inside ), true );
	test( "point clearly outside", bsp( a, b, c, outside ), false );
	test( "point on an edge", bsp( a, b, c, onEdge ), false );
	test( "point on a vertex", bsp( a, b, c, onVertex ), false );
	test( "point just outside a vertex", bsp( a, b, c, justOutside ), false );
	test( "point just inside near a vertex", bsp( a, b, c, nearVertexInside ), true );

	return ( 0 );
}
