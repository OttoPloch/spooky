#pragma once
#include <iostream>
#include "game_data.hpp"
#include "asset_manager.hpp"
#include "cute_c2.h"

static void setSpriteSize( sf::Sprite& sprite, sf::Vector2f desired_size )
{
	sf::Vector2f base_size = static_cast<sf::Vector2f>( sprite.getTextureRect().size );

	sprite.setScale( { desired_size.x / base_size.x, desired_size.y / base_size.y } );
}

static sf::Vector2f getSpriteSize( sf::Sprite& sprite)
{
	return sprite.getGlobalBounds().size;
}

static float getSpriteBorder( sf::Sprite& sprite, char side )
{
	float border = 0;

	sf::Vector2f origin = sprite.getOrigin();
	sprite.setOrigin( { 0, 0 } );

	 if ( side == 'l' )
		 border = sprite.getPosition().x;
	 else if ( side == 'r' )
		 border = sprite.getPosition().x + sprite.getGlobalBounds().size.x;
	 else if ( side == 't' )
		 border = sprite.getPosition().y;
	 else if ( side == 'b' )
		 border = sprite.getPosition().y + sprite.getGlobalBounds().size.y;
	 else
		 std::cerr << "ERROR cannot get border of sprite with invalid side '" << side << "'.\n";

	sprite.setOrigin( origin );
	
	return border;
}

static sf::Vector2f getSpriteCenter( sf::Sprite& sprite )
{
	return { sprite.getGlobalBounds().position.x + sprite.getGlobalBounds().size.x / 2.f, sprite.getGlobalBounds().position.y + sprite.getGlobalBounds().size.y / 2.f };	
}

static sf::IntRect getSpriteAnimationRect( sf::Sprite& sprite, int frame_width, int frame_height, sf::Vector2f sprite_velocity, float animation_length )
{
	sf::IntRect animation_rect( { 0, 0 }, { frame_width, frame_height } );

	if ( sprite_velocity.length() < MIN_VEL_TO_NOT_BE_IDLE )
		animation_rect.position.y = 0;
	else if ( std::fabs( sprite_velocity.y ) > std::fabs( sprite_velocity.x ) )
	{
		if ( sprite_velocity.y > 0 )
			animation_rect.position.y = frame_height * 1;
		else if ( sprite_velocity.y < 0 )
			animation_rect.position.y = frame_height * 2;
	}
	else
	{
		if ( sprite_velocity.x > 0 )
			animation_rect.position.y = frame_height * 3;
		else if ( sprite_velocity.x < 0 )
			animation_rect.position.y = frame_height * 4;
	}

	animation_rect.position.x = frame_width * static_cast<int>( 4 * std::fmod( GAME_CLOCK.getElapsedTime().asSeconds(), animation_length ) / animation_length );

	return animation_rect;
}

static void initBackgroundSprite( sf::Sprite& sprite, WindowData& window_data, std::string texture_name, AssetManager& assets )
{
	if ( texture_name == "" || assets.positions.find( texture_name ) == assets.positions.end() )
	{
		setSpriteSize( sprite, window_data.frame.size );
		sprite.setPosition( window_data.frame.position );
	}
	else
	{
		sprite.setScale( { window_data.frame.size.x / 4000, window_data.frame.size.y / 3000 } );
		sprite.setPosition( assets.positions.find( texture_name )->second );
	}
}

static float getRectBorder( sf::FloatRect rect, char side )
{
	if ( side == 'l' )
		return rect.position.x;
	else if ( side == 'r' )
		return rect.position.x + rect.size.x;
	else if ( side == 't' )
		return rect.position.y;
	else if ( side == 'b' )
		return rect.position.y + rect.size.y;

	return 0;
}

static void log( sf::Vector2f v, bool new_line = true )
{
	std::cout << v.x << ", " << v.y;
	if (new_line) std::cout << '\n';
}

static c2v SF_to_c2_vec( sf::Vector2f sf_vec )
{
	return { sf_vec.x, sf_vec.y };
}