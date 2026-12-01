#include "colliders.hpp"

LevelCollider::LevelCollider( std::vector<c2v> points )
{
	poly_collider.count = points.size();
	
	// FOR DEBUG PURPOSES
	debug_collider_shape.setPointCount( points.size() );

	for ( int i = 0; i < points.size(); i++ )
	{
		poly_collider.verts[i] = points[i];

		// FOR DEBUG PURPOSES
		debug_collider_shape.setPoint( i, { points[i].x, points[i].y } );
	}

	c2MakePoly( &poly_collider );

	// FOR DEBUG PURPOSES
	debug_collider_shape.setFillColor( sf::Color::Transparent );
	debug_collider_shape.setOutlineColor( sf::Color::Red );
	debug_collider_shape.setOutlineThickness( 2.f );
}
