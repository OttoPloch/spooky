#pragma once
#include <vector>
#include <map>
#include <SFML/Graphics.hpp>
#include <memory>
#include "colliders.hpp"

static const float FRICTION = .8;
static const float MIN_VEL_TO_NOT_BE_IDLE = .5;

static sf::Clock GAME_CLOCK;

struct Level
{
	Level( float base_player_scale, bool make_footprints );

	const float base_player_scale;
	const bool make_footprints;
	std::map<std::string, sf::Texture> textures;

	std::map<int, std::vector<sf::Sprite>> objects;
	std::vector<LevelCollider> colliders;
};

static std::map<int, std::unique_ptr<Level>> levels;
