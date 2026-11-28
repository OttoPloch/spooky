#include <SFML/Graphics.hpp>
#include <iostream>
#include "player.hpp"
#include "sprite_utils.hpp"
#include "game_data.hpp"
#include "asset_manager.hpp"

AssetManager assets;
WindowData window_data;

void handleEvents( sf::RenderWindow& window, Player& player )
{
	while ( const std::optional event = window.pollEvent() )
	{
		if ( event->is<sf::Event::Closed>() )
			window.close();
		if ( const auto resized = event->getIf<sf::Event::Resized>() )
			window.setView( window_data.window_view );
		if ( const auto keyPressed = event->getIf<sf::Event::KeyPressed>() )
		{
			if ( keyPressed->code == sf::Keyboard::Key::F11 )
			{
				if ( window_data.window_state == sf::State::Windowed ) window_data.window_state = sf::State::Fullscreen;
				else window_data.window_state = sf::State::Windowed;

				sf::VideoMode used_vm = window_data.video_mode;
				if ( window_data.window_state == sf::State::Fullscreen ) used_vm = sf::VideoMode::getDesktopMode();

				window.create( used_vm, window_data.window_title, window_data.window_style, window_data.window_state );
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
	window_data.window_style = sf::Style::Default;
	window_data.window_state = sf::State::Windowed;
	window_data.window_view = sf::View( sf::FloatRect( { 0, 0 }, { 1920, 1080 } ) );
	window_data.frame = sf::FloatRect( { static_cast<float>( window_data.window_view.getSize().x * (1./8) ), 0 }, { static_cast<float>( window_data.window_view.getSize().y*(4./3) ), window_data.window_view.getSize().y } );

	sf::RenderWindow window( window_data.video_mode, window_data.window_title, window_data.window_style, window_data.window_state );
	window.setView( window_data.window_view );
	window.setFramerateLimit( 60 );

	sf::RectangleShape border_bar( { static_cast<float>( window_data.window_view.getSize().x * (1./8) ), window_data.window_view.getSize().y } );
	border_bar.setFillColor( sf::Color::Black );
	border_bar.setPosition( { 0, 0 } );



	levels[0] = std::make_unique<Level>( 1.6, true );

	initBackgroundSprite( levels[0]->objects[0].emplace_back( sf::Sprite( *assets.get( "base" ) ) ), window_data );	
	initBackgroundSprite( levels[0]->objects[10].emplace_back( sf::Sprite( *assets.get( "receiver" ) ) ), window_data );
	initBackgroundSprite( levels[0]->objects[10].emplace_back( sf::Sprite( *assets.get( "window" ) ) ), window_data );
	initBackgroundSprite( levels[0]->objects[10].emplace_back( sf::Sprite( *assets.get( "pot" ) ) ), window_data );

	int curr_level = 0;

	Player player( window_data );

	while ( window.isOpen() )
	{
		handleEvents( window, player );

		player.update( *levels[curr_level] );

	

		window.clear( sf::Color( 205, 155, 55 ) );



		bool has_drawn_player = false;
		for ( auto& entry : levels[curr_level]->objects )
		{
			if ( !has_drawn_player && entry.first >= player.player_z )
			{
				player.draw( window );
				has_drawn_player = true;
			}
			
			for ( auto& s : entry.second )
				window.draw( s );
		}

		// window.draw( border_bar );
		// border_bar.setPosition( { static_cast<float>( window_data.window_view.getSize().x * (7./8) ), 0 } );
		// window.draw( border_bar );
		// border_bar.setPosition( { 0, 0 } );


		window.display();
	}
}

