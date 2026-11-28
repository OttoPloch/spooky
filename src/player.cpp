#include "player.hpp"
#include "sprite_utils.hpp"

Player::Player( const WindowData& window_data ): window_data( window_data ), player_texture( "assets/player_black.png" ), player_sprite( player_texture )
{
	player_base_size = { 50, 50*(14./8) };

	player_sprite.setPosition( { 900, 900 } );
	// player_sprite.setTextureRect( sf::IntRect( { 0, 0 }, { 8, 16 } ) );
	setSpriteSize( player_sprite, player_base_size ); 

	player_speed = 1.5;
	player_animation_length = 2;
	player_boost_cooldown = 3;
	player_boost_strength = 8;

	player_z = 5;
}

void Player::update( Level& curr_level )
{
		sf::Vector2f new_velocity( 0, 0 );
		if ( sf::Keyboard::isKeyPressed( sf::Keyboard::Key::W ) )
			new_velocity.y = -player_speed;	
		if ( sf::Keyboard::isKeyPressed( sf::Keyboard::Key::A ) )
			new_velocity.x = -player_speed;	
		if ( sf::Keyboard::isKeyPressed( sf::Keyboard::Key::S ) )
			new_velocity.y = player_speed;	
		if ( sf::Keyboard::isKeyPressed( sf::Keyboard::Key::D ) )
			new_velocity.x = player_speed;	

		if ( new_velocity.x != 0 && new_velocity.y != 0 )
			new_velocity = new_velocity.normalized() * player_speed;



		if ( std::fabs( new_velocity.x ) > std::fabs( player_velocity.x * FRICTION ) )
			player_velocity.x = new_velocity.x;
		else
			player_velocity.x *= FRICTION;

		if ( std::fabs( new_velocity.y ) > std::fabs( player_velocity.y * FRICTION ) )
			player_velocity.y = new_velocity.y;
		else
			player_velocity.y *= FRICTION;



		float y_pos_percent = player_sprite.getPosition().y / window_data.window_view.getSize().y;
		
		// TEMP, maybe make this a setting
		y_pos_percent = pow( y_pos_percent, 2 );

		player_sprite.move( { player_velocity.x * y_pos_percent, player_velocity.y * y_pos_percent } );

		player_sprite.setPosition( sf::Vector2f( std::max( player_sprite.getPosition().x, window_data.frame.position.x ), std::max( player_sprite.getPosition().y, window_data.frame.position.y ) ) );
		player_sprite.setPosition( sf::Vector2f( std::min( getSpriteBorder( player_sprite, 'l' ), getRectBorder( window_data.frame, 'r' ) - getSpriteSize( player_sprite ).x ), std::min( getSpriteBorder( player_sprite, 't' ), getRectBorder( window_data.frame, 'b' ) - getSpriteSize( player_sprite ).y ) ) );



		// player_sprite.setTextureRect( getSpriteAnimationRect( player_sprite, 8, 16, player_velocity, player_animation_length ) );

		setSpriteSize( player_sprite, sf::Vector2f( player_base_size.x * curr_level.base_player_scale * y_pos_percent, player_base_size.y * curr_level.base_player_scale * y_pos_percent ) );

		updateFootprints();

		// TEMP, thought this would look cool. like redacted
		// float snap_size = 1;
		// player_sprite.move( { -std::fmod( player_sprite.getPosition().x, snap_size ), -std::fmod( player_sprite.getPosition().y, snap_size ) } );
}

void Player::draw( sf::RenderWindow& window )
{
	for (auto& fp : footprints) window.draw( fp );
	window.draw( player_sprite );
}

void Player::updateFootprints()
{
	if ( player_velocity.length() > MIN_VEL_TO_NOT_BE_IDLE && std::fmod( GAME_CLOCK.getElapsedTime().asSeconds(), player_animation_length / 6 ) < .02 )
	{
		float fp_offset;
		if ( std::fmod( GAME_CLOCK.getElapsedTime().asSeconds(), player_animation_length / 2. ) < .02 )
			fp_offset = -5;
		else
			fp_offset = 1;

			sf::RectangleShape new_fp( { 6, 4 } );
			new_fp.setFillColor( sf::Color( 5, 5, 7, 55 ) );
			new_fp.setPosition( { getSpriteCenter( player_sprite ).x + fp_offset, getSpriteBorder( player_sprite, 'b' ) - 15 } );

			footprints.emplace_back( new_fp );
		}
}
