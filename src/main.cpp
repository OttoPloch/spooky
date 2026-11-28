#include <SFML/Graphics.hpp>
#include <iostream>
#include "player.hpp"
#include "sprite_utils.hpp"
#include "game_data.hpp"
#include "asset_manager.hpp"

AssetManager assets;

WindowData window_data;

void log( sf::Vector2f v, bool new_line = true )
{
	std::cout << v.x << ", " << v.y;
	if (new_line) std::cout << '\n';
}

void handleEvents( sf::RenderWindow& window, Player& player )
{
	while ( const std::optional event = window.pollEvent() )
	{
		if ( event->is<sf::Event::Closed>() )
			window.close();
		if ( const auto resized = event->getIf<sf::Event::Resized>() )
			window.setView( window_data.window_view );
			// window.setView( sf::View( sf::FloatRect( { 0, 0 }, static_cast<sf::Vector2f>( window.getSize() ) ) ) );
		if ( const auto keyPressed = event->getIf<sf::Event::KeyPressed>() )
		{
			if ( keyPressed->code == sf::Keyboard::Key::F11 )
			{
				if ( window_data.window_state == sf::State::Windowed ) window_data.window_state = sf::State::Fullscreen;
				else window_data.window_state = sf::State::Windowed;

				sf::VideoMode used_vm = window_data.video_mode;
				if ( window_data.window_state == sf::State::Fullscreen ) used_vm = sf::VideoMode::getDesktopMode();

				window.create( used_vm, window_data.window_title, window_data.window_state );
				window.setFramerateLimit( 60 );
			}
			else if ( keyPressed->code == sf::Keyboard::Key::Escape )
			{
				window.close();
			}
			else if ( keyPressed->code == sf::Keyboard::Key::LShift )
			{
				if ( player.player_boost_cooldown_clock.getElapsedTime().asSeconds() >= player.player_boost_cooldown )
				{
					player.player_velocity *= player.player_boost_strength;
					player.player_boost_cooldown_clock.restart();
				}
			}
		}
	}
}

int main()
{
	window_data.video_mode = sf::VideoMode( { 1600, 900 } );
	window_data.window_title = "does it need a title?";
	window_data.window_state = sf::State::Windowed;
	window_data.window_view = sf::View( sf::FloatRect( { 0, 0 }, { 1920, 1080 } ) );
	window_data.frame = sf::FloatRect( { static_cast<float>( window_data.window_view.getSize().x * (1./8) ), 0 }, { 1080*(4./3), 1080 } );

	sf::RenderWindow window( window_data.video_mode, window_data.window_title, window_data.window_state );
	window.setView( window_data.window_view );
	window.setFramerateLimit( 60 );

	sf::RectangleShape border_bar( { static_cast<float>( window_data.window_view.getSize().x * (1./8) ), window_data.window_view.getSize().y } );
	border_bar.setFillColor( sf::Color::Black );
	border_bar.setPosition( { 0, 0 } );



	sf::Texture background_texture( "assets/background_full.jpg" );
	sf::Sprite background_full( background_texture );
	setSpriteSize( background_full, { static_cast<float>( window_data.window_view.getSize().y * (4./3) ), window_data.window_view.getSize().y } );
	background_full.setPosition( { static_cast<float>( window_data.window_view.getSize().x * (1./8) ), 0 } );

	levels[0] = std::make_unique<Level>( 1, true );
	levels[0]->objects[10].emplace_back( sf::Sprite( *assets.get( "receiver" ) ) );
	levels[0]->objects[10][0].setPosition( { 50, 50 } );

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

	Player player( window_data );

	while ( window.isOpen() )
	{
		handleEvents( window, player );

		player.update();

	

		window.clear( sf::Color( 205, 155, 55 ) );

		// window.draw( background_full );

		window.draw( background_base );

		player.draw( window );

		window.draw( background_receiver );
		window.draw( background_window );
		window.draw( background_pot );

		for ( auto& object_layer : levels[0]->objects )
		{
			for ( auto& s : object_layer.second )
			{
				window.draw( s );
			}
		}

		// window.draw( border_bar );
		// border_bar.setPosition( { static_cast<float>( window_data.window_view.getSize().x * (7./8) ), 0 } );
		// window.draw( border_bar );
		// border_bar.setPosition( { 0, 0 } );
		window.display();
	}
}

