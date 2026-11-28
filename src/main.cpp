#include <SFML/Graphics.hpp>
#include <iostream>

sf::VideoMode video_mode( { 1600, 900 } );
std::string window_title = "does it need a title?";
sf::State window_state = sf::State::Windowed;
sf::View window_view( sf::FloatRect( { 0, 0 }, { 1920, 1080 } ) );

sf::Clock game_clock;

const float friction = .8;
const float y_slope = 1.8;
const float min_velocity_to_not_be_idle = .5;

struct PlayerData
{
	sf::Texture player_texture;

	float player_speed;
	sf::Vector2f player_velocity;
	float player_animation_length;
	sf::Clock player_boost_cooldown_clock;
	float player_boost_cooldown;
	float player_boost_strength;
} player_data;

void log( sf::Vector2f v, bool new_line = true )
{
	std::cout << v.x << ", " << v.y;
	if (new_line) std::cout << '\n';
}

void setSpriteSize( sf::Sprite& sprite, sf::Vector2f desired_size )
{
	sf::Vector2f base_size = static_cast<sf::Vector2f>( sprite.getTextureRect().size );

	sprite.setScale( { desired_size.x / base_size.x, desired_size.y / base_size.y } );
}

sf::Vector2f getSpriteSize( sf::Sprite& sprite)
{
	return sprite.getGlobalBounds().size;
}

float getSpriteBorder( sf::Sprite& sprite, char side )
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

sf::Vector2f getSpriteCenter( sf::Sprite& sprite )
{
	return { static_cast<float>( sprite.getGlobalBounds().position.x + sprite.getGlobalBounds().size.x / 2. ), static_cast<float>( sprite.getGlobalBounds().position.y + sprite.getGlobalBounds().size.y / 2. ) };	
}

sf::IntRect getSpriteAnimationRect( sf::Sprite& sprite, int frameWidth, int frameHeight, sf::Vector2f sprite_velocity, float animation_length )
{
	sf::IntRect animation_rect( { 0, 0 }, { frameWidth, frameHeight } );

	if ( sprite_velocity.length() < min_velocity_to_not_be_idle )
		animation_rect.position.y = 0;
	else if ( std::fabs( sprite_velocity.y ) > std::fabs( sprite_velocity.x ) )
	{
		if ( sprite_velocity.y > 0 )
			animation_rect.position.y = frameHeight * 1;
		if ( sprite_velocity.y < 0 )
			animation_rect.position.y = frameHeight * 2;
	}
	else
	{
		if ( sprite_velocity.x > 0 )
			animation_rect.position.y = frameHeight * 3;
		if ( sprite_velocity.x < 0 )
			animation_rect.position.y = frameHeight * 4;
	}
	
	float animation_progress = std::fmod( game_clock.getElapsedTime().asSeconds(), animation_length ) / animation_length;
	animation_rect.position.x = frameWidth * static_cast<int>( 4 * animation_progress );
	
	return animation_rect;
}

void handleEvents( sf::RenderWindow& window)
{
	while ( const std::optional event = window.pollEvent() )
	{
		if ( event->is<sf::Event::Closed>() )
			window.close();
		if ( const auto resized = event->getIf<sf::Event::Resized>() )
			window.setView( window_view );
			// window.setView( sf::View( sf::FloatRect( { 0, 0 }, static_cast<sf::Vector2f>( window.getSize() ) ) ) );
		if ( const auto keyPressed = event->getIf<sf::Event::KeyPressed>() )
		{
			if ( keyPressed->code == sf::Keyboard::Key::F11 )
			{
				if ( window_state == sf::State::Windowed ) window_state = sf::State::Fullscreen;
				else window_state = sf::State::Windowed;

				sf::VideoMode used_vm = video_mode;
				if ( window_state == sf::State::Fullscreen ) used_vm = sf::VideoMode::getDesktopMode();

				window.create( used_vm, window_title, window_state );
				window.setFramerateLimit( 60 );
			}
			else if ( keyPressed->code == sf::Keyboard::Key::Escape )
			{
				window.close();
			}
			else if ( keyPressed->code == sf::Keyboard::Key::LShift )
			{
				if ( player_data.player_boost_cooldown_clock.getElapsedTime().asSeconds() >= player_data.player_boost_cooldown )
				{
					player_data.player_velocity *= player_data.player_boost_strength;
					player_data.player_boost_cooldown_clock.restart();
				}
			}
		}
	}
}

int main()
{
	sf::RenderWindow window( video_mode, window_title, window_state );
	window.setView( window_view );
	window.setFramerateLimit( 60 );

	sf::RectangleShape border_bar( { static_cast<float>( window_view.getSize().x * (1./8) ), window_view.getSize().y } );
	border_bar.setFillColor( sf::Color::Black );
	border_bar.setPosition( { 0, 0 } );



	sf::Texture background_texture( "assets/background_full.jpg" );
	sf::Sprite background_full( background_texture );
	setSpriteSize( background_full, { static_cast<float>( window_view.getSize().y * (4./3) ), window_view.getSize().y } );
	background_full.setPosition( { static_cast<float>( window_view.getSize().x * (1./8) ), 0 } );

	sf::Texture background_texture_base( "assets/background_base.png" );
	sf::Texture background_texture_receiver( "assets/background_receiver.png" );	
	sf::Texture background_texture_window( "assets/background_window.png" );
	sf::Texture background_texture_pot( "assets/background_pot.png" );

	sf::Sprite background_base( background_texture_base );
	sf::Sprite background_receiver( background_texture_receiver );
	sf::Sprite background_window( background_texture_window );
	sf::Sprite background_pot( background_texture_pot );

	setSpriteSize( background_base, getSpriteSize( background_full ) );
	setSpriteSize( background_receiver, getSpriteSize( background_full ) );
	setSpriteSize( background_window, getSpriteSize( background_full ) );
	setSpriteSize( background_pot, getSpriteSize( background_full ) );

	background_base.setPosition( background_full.getPosition() );
	background_receiver.setPosition( background_full.getPosition() );
	background_window.setPosition( background_full.getPosition() );
	background_pot.setPosition( background_full.getPosition() );



	player_data.player_texture = sf::Texture( "assets/player.png" );
	sf::Sprite player( player_data.player_texture );
	player.setPosition( { 900, 900 } );
	player.setTextureRect( sf::IntRect( { 0, 0 }, { 8, 12 } ) );
	setSpriteSize( player, { 50, 75 } ); 

	player_data.player_speed = 2;
	player_data.player_animation_length = 2;
	player_data.player_boost_cooldown = 3;
	player_data.player_boost_strength = 8;

	std::vector<sf::RectangleShape> footprints;

	while ( window.isOpen() )
	{
		handleEvents( window );



		sf::Vector2f new_velocity( 0, 0 );
		if ( sf::Keyboard::isKeyPressed( sf::Keyboard::Key::W ) )
			new_velocity.y = -player_data.player_speed;	
		if ( sf::Keyboard::isKeyPressed( sf::Keyboard::Key::A ) )
			new_velocity.x = -player_data.player_speed;	
		if ( sf::Keyboard::isKeyPressed( sf::Keyboard::Key::S ) )
			new_velocity.y = player_data.player_speed;	
		if ( sf::Keyboard::isKeyPressed( sf::Keyboard::Key::D ) )
			new_velocity.x = player_data.player_speed;	

		if ( new_velocity.x != 0 && new_velocity.y != 0 )
			new_velocity = new_velocity.normalized() * player_data.player_speed;



		if ( std::fabs( new_velocity.x ) > std::fabs( player_data.player_velocity.x * friction ) )
			player_data.player_velocity.x = new_velocity.x;
		else
			player_data.player_velocity.x *= friction;

		if ( std::fabs( new_velocity.y ) > std::fabs( player_data.player_velocity.y * friction ) )
			player_data.player_velocity.y = new_velocity.y;
		else
			player_data.player_velocity.y *= friction;



		float y_pos_percent = player.getPosition().y / window_view.getSize().y;

		player.move( { player_data.player_velocity.x * y_pos_percent, player_data.player_velocity.y * y_pos_percent } );

		player.setPosition( { std::max( player.getPosition().x, background_full.getPosition().x ), std::max( player.getPosition().y, background_full.getPosition().y ) } );
		player.setPosition( { std::min( getSpriteBorder( player, 'l' ), getSpriteBorder( background_full, 'r' ) - getSpriteSize( player ).x ), std::min( getSpriteBorder( player, 't' ), getSpriteBorder( background_full, 'b' ) - getSpriteSize( player ).y ) } );



		player.setTextureRect( getSpriteAnimationRect( player, 8, 12, player_data.player_velocity, player_data.player_animation_length ) );

		
		setSpriteSize( player, { 50 * y_pos_percent, 75 * y_pos_percent } );



		if ( player_data.player_velocity.length() > min_velocity_to_not_be_idle && std::fmod( game_clock.getElapsedTime().asSeconds(), player_data.player_animation_length / 8 ) < .02 )
		{
			float fp_offset;
			if ( std::fmod( game_clock.getElapsedTime().asSeconds(), player_data.player_animation_length / 2. ) < .02 )
				fp_offset = -5;
			else
				fp_offset = 1;

			sf::RectangleShape new_fp( { 6, 4 } );
			new_fp.setFillColor( sf::Color( 5, 5, 7, 55 ) );
			new_fp.setPosition( { getSpriteCenter( player ).x + fp_offset, getSpriteBorder( player, 'b' ) } );

			footprints.emplace_back( new_fp );
		}



		window.clear( sf::Color( 205, 155, 55 ) );

		// window.draw( background_full );

		window.draw( background_base );

		for (auto& fp : footprints) window.draw( fp );
		window.draw( player );

		window.draw( background_receiver );
		window.draw( background_window );
		window.draw( background_pot );

		// window.draw( border_bar );
		// border_bar.setPosition( { static_cast<float>( window_view.getSize().x * (7./8) ), 0 } );
		// window.draw( border_bar );
		// border_bar.setPosition( { 0, 0 } );
		window.display();
	}
}

