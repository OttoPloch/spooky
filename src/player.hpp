#pragma once
#include <SFML/Graphics.hpp>
#include "window_data.hpp"
#include "game_data.hpp"
#include "cute_c2.h"
#include <SFML/Audio.hpp>
#include "random.hpp"

enum class FOOT
{
	LEFT,
	RIGHT
};

class Player
{
public:
	Player( const WindowData& window_data, Random& random );

	void update( Level& curr_level, float dt );

	void drawFootprints( sf::RenderWindow& window );

  void boost();

	sf::Vector2f player_base_size;

	sf::Texture player_texture;
	sf::Sprite player_sprite;

	float player_speed;
	sf::Vector2f player_velocity;
	float player_animation_length;
	sf::Clock player_boost_cooldown_clock;
	float player_boost_cooldown;
	float player_boost_strength;

	int player_z;

	std::vector<sf::ConvexShape> footprints;

	c2Circle player_collider;
	// FOR DEBUG PURPOSES
	sf::CircleShape debug_collider_shape;
  bool debug_ignore_collisions;
private:
	void updateFootprints( float dt );

	const WindowData& window_data;

  Random& random;

	const float footprint_cooldown;
	float footprint_timer;
	FOOT which_foot;

  sf::SoundBuffer footprint_sound_buffer;
  sf::Sound footprint_sound;

  sf::SoundBuffer boost_sound_buffer;
  sf::Sound boost_sound;
};
