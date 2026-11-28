#pragma once
#include <SFML/Graphics.hpp>
#include "window_data.hpp"

class Player
{
public:
	Player( const WindowData& window_data );

	void update();

	void draw( sf::RenderWindow& window );

	sf::Texture player_texture;
	sf::Sprite player_sprite;

	float player_speed;
	sf::Vector2f player_velocity;
	float player_animation_length;
	sf::Clock player_boost_cooldown_clock;
	float player_boost_cooldown;
	float player_boost_strength;

	std::vector<sf::RectangleShape> footprints;
private:
	void updateFootprints();

	const WindowData& window_data;
};
