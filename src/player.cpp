#include "player.hpp"
#include "utils.hpp"
#include "colliders.hpp"

std::array<sf::Vector2f, 8> generateEllipse( sf::Vector2f center, sf::Vector2f size )
{
	std::array<sf::Vector2f, 8> ellipse;

	sf::Vector2f tl( center.x - size.x / 2., center.y - size.y / 2. );

	ellipse[0] = { tl.x, center.y };
	ellipse[1] = { tl.x + size.x / 5.f, center.y - size.y / 2.3f };
	ellipse[2] = { tl.x + size.x / 2.f, center.y - size.y / 2.f };
	ellipse[3] = { tl.x + size.x * 4.f/5, center.y - size.y / 2.3f };
	ellipse[4] = { tl.x + size.x, center.y };
	ellipse[5] = { ellipse[3].x, center.y + size.y / 2.3f };
	ellipse[6] = { ellipse[2].x, center.y + size.y / 2.f };
	ellipse[7] = { ellipse[1].x, center.y + size.y / 2.3f };

	return ellipse;
}

Player::Player( const WindowData& window_data, Random& random ): window_data( window_data ), random( random ), player_texture( "assets/player_black.png" ), player_sprite( player_texture ), footprint_cooldown( .6 ), footprint_sound_buffer( "assets/footprint.wav" ), footprint_sound( footprint_sound_buffer ), boost_sound_buffer( "assets/boost.wav" ), boost_sound( boost_sound_buffer )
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

	footprint_timer = footprint_cooldown;
	which_foot = FOOT::LEFT;

  footprint_sound.setPan( -1.f );
  boost_sound.setVolume( 10.f );

	player_collider.r = 50;

	// FOR DEBUG PURPOSES
	debug_collider_shape.setFillColor( sf::Color::Transparent );
	debug_collider_shape.setOutlineColor( sf::Color::Green );
	debug_collider_shape.setOutlineThickness( 1.f );
  debug_ignore_collisions = false;
}

void Player::update( Level& curr_level, float dt )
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

		player_sprite.move( { player_velocity.x * y_pos_percent, player_velocity.y * pow( y_pos_percent, 1.5f ) } );






		player_sprite.setPosition( sf::Vector2f( std::max( player_sprite.getPosition().x, window_data.frame.position.x + getSpriteSize( player_sprite ).x / 2.f ), std::max( player_sprite.getPosition().y, window_data.frame.position.y + getSpriteSize( player_sprite ).y ) ) );
		player_sprite.setPosition( sf::Vector2f( std::min( player_sprite.getPosition().x, getRectBorder( window_data.frame, 'r' ) - getSpriteSize( player_sprite ).x / 2.f ), std::min( player_sprite.getPosition().y, getRectBorder( window_data.frame, 'b' ) ) ) );

		player_collider.r = getSpriteSize( player_sprite ).x / 3.f;
		player_collider.p = { getSpriteCenter( player_sprite ).x, getSpriteBorder( player_sprite, 'b' ) - player_collider.r };

		std::vector<LevelCollider>& level_colliders = curr_level.colliders;
		for ( auto& c : level_colliders )
		{
			c2Manifold m;
			c2CircletoPolyManifold( player_collider, &c.poly_collider, NULL, &m );

      if ( debug_ignore_collisions ) continue;

			if ( m.count > 0 )
			{
				player_collider.p.x -= m.n.x * m.depths[0];
				player_collider.p.y -= m.n.y * m.depths[0];
			}
		}

		player_sprite.setPosition( { player_collider.p.x, player_collider.p.y + player_collider.r } );

		// FOR DEBUG PURPOSES
		debug_collider_shape.setRadius( player_collider.r );
		debug_collider_shape.setOrigin( { player_collider.r, player_collider.r } );
		debug_collider_shape.setPosition( { player_collider.p.x, player_collider.p.y } );








		setSpriteSize( player_sprite, sf::Vector2f( player_base_size.x * curr_level.base_player_scale * y_pos_percent, player_base_size.y * curr_level.base_player_scale * y_pos_percent ) );
		
    player_sprite.setOrigin( { player_sprite.getTexture().getSize().x / 2.f, static_cast<float>( player_sprite.getTexture().getSize().y ) } );
    // std::cout << player_sprite.getOrigin().x << ", " << player_sprite.getOrigin().y << '\n';
    // std::cout << "pos: ";
    // log( player_sprite.getPosition() );

		updateFootprints( dt );

		// TEMP, thought this would look cool. like redacted
		// float snap_size = 1;
		// player_sprite.move( { -std::fmod( player_sprite.getPosition().x, snap_size ), -std::fmod( player_sprite.getPosition().y, snap_size ) } );
}

void Player::drawFootprints( sf::RenderWindow& window )
{
	for (auto& fp : footprints) window.draw( fp );
}

void Player::boost()
{
  if ( player_velocity.length() < .5f )
    return;

  if ( player_boost_cooldown_clock.getElapsedTime().asSeconds() >= player_boost_cooldown )
	{
    player_velocity *= player_boost_strength;
    player_boost_cooldown_clock.restart();

    // the base pitch is set to 2 because the sound is kinda long, otherwise base should be 1
    boost_sound.setPitch( 2.f + ( random.getRandInt( -7, 0 ) / 10.f ) );
    boost_sound.play();
  }
}

void Player::updateFootprints( float dt )
{
  footprint_timer -= dt * ( player_velocity.length() / player_speed );

	if ( player_velocity.length() < MIN_VEL_TO_NOT_BE_IDLE )
		return;

	if ( footprint_timer > 0 )
		return;

	footprint_timer = footprint_cooldown;

	sf::Vector2f fp_size = getSpriteSize( player_sprite );
	fp_size.x *= (2./player_sprite.getTexture().getSize().x);
	fp_size.y *= (.8/player_sprite.getTexture().getSize().y);

	sf::Vector2f fp_offset( 0, 0 );

	if ( std::abs( player_velocity.x ) > std::abs( player_velocity.y ) )
		( which_foot == FOOT::LEFT ) ? fp_offset.y = -fp_size.y : fp_offset.y = fp_size.y;
	else
		( which_foot == FOOT::RIGHT ) ? fp_offset.x = -fp_size.x : fp_offset.x = fp_size.x;

	if ( which_foot == FOOT::LEFT )
		which_foot = FOOT::RIGHT;
	else
		which_foot = FOOT::LEFT;

	std::array<sf::Vector2f, 8> fp_points = generateEllipse( { 0, 0 }, fp_size );
	sf::ConvexShape new_fp( fp_size.x );
	new_fp.setPointCount( 8 );
	for ( int i = 0; i < 8; i++ )
		new_fp.setPoint( i, fp_points[i] );
	new_fp.setFillColor( sf::Color( 45, 45, 57, 95 ) );
	new_fp.setOrigin( { fp_size.x / 2.f, fp_size.y / 2.f } );
	new_fp.setPosition( { getSpriteCenter( player_sprite ).x + fp_offset.x, getSpriteBorder( player_sprite, 'b' ) - getSpriteSize( player_sprite ).y * (1.f/5) + fp_offset.y } );

	footprints.emplace_back( new_fp );

  footprint_sound.setPitch( 1.f + ( random.getRandInt( -2, 3 ) / 10.f ) );
  footprint_sound.play();
  footprint_sound.setPan( footprint_sound.getPan() * -1 );
}

