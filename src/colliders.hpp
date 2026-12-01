#pragma once
#include <SFML/Graphics.hpp>
#include "cute_c2.h"

class LevelCollider
{
public:
	LevelCollider( std::vector<c2v> points );

	c2Poly poly_collider;
	// FOR DEBUG PURPOSES
	sf::ConvexShape debug_collider_shape;
};
