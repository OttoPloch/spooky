#include <SFML/Graphics.hpp>
#include <iostream>
#include "player.hpp"
#include "sprite_utils.hpp"
#include "game_data.hpp"
#include "asset_manager.hpp"
#include <algorithm>

WindowData window_data;

void changeLevel( int new_level, char direction, WindowData& window_data, Player& player )
{
	if ( direction == 'l' )
		player.player_sprite.setPosition( { getRectBorder( window_data.frame, 'r' ) - getSpriteSize( player.player_sprite ).x, player.player_sprite.getPosition().y } );
	else if ( direction == 'r' )
		player.player_sprite.setPosition( { getRectBorder( window_data.frame, 'l' ), player.player_sprite.getPosition().y } );
	else
		std::cerr << "ERROR: invalid direction '" << direction << "' when trying to change level.\n";

	player.footprints.clear();
}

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
	sf::Clock dt_clock;

	window_data.video_mode = sf::VideoMode( { 1600, 900 } );
	window_data.window_title = "does it need a title?";
	window_data.window_style = sf::Style::Default;
	window_data.window_state = sf::State::Windowed;
	window_data.window_view = sf::View( sf::FloatRect( { 0, 0 }, { 1920, 1080 } ) );
	window_data.frame = sf::FloatRect( { static_cast<float>( window_data.window_view.getSize().x * (1./8) ), 0 }, { static_cast<float>( window_data.window_view.getSize().y*(4./3) ), window_data.window_view.getSize().y } );

	sf::RenderWindow window( window_data.video_mode, window_data.window_title, window_data.window_style, window_data.window_state );
	window.setView( window_data.window_view );
	window.setFramerateLimit( 60 );

	AssetManager assets( window_data );

	// sf::RectangleShape border_bar( { static_cast<float>( window_data.window_view.getSize().x * (1./8) ), window_data.window_view.getSize().y } );
	// border_bar.setFillColor( sf::Color::Black );
	// border_bar.setPosition( { 0, 0 } );

	Player player( window_data );



	int curr_level = 0;

	levels[0] = std::make_unique<Level>( 2.6, true );
	initBackgroundSprite( levels[0]->objects[0].emplace_back( sf::Sprite( *assets.get( "full" ) ) ), window_data, "", assets );	
	initBackgroundSprite( levels[0]->objects[10].emplace_back( sf::Sprite( *assets.get( "receiver" ) ) ), window_data, "", assets );
	initBackgroundSprite( levels[0]->objects[10].emplace_back( sf::Sprite( *assets.get( "window" ) ) ), window_data, "", assets );
	initBackgroundSprite( levels[0]->objects[10].emplace_back( sf::Sprite( *assets.get( "pot" ) ) ), window_data, "", assets );
	initBackgroundSprite( levels[0]->objects[10].emplace_back( sf::Sprite( *assets.get( "pool" ) ) ), window_data, "", assets );
	initBackgroundSprite( levels[0]->objects[5].emplace_back( sf::Sprite( *assets.get( "bush" ) ) ), window_data, "bush", assets );
	initBackgroundSprite( levels[0]->objects[5].emplace_back( sf::Sprite( *assets.get( "leaves" ) ) ), window_data, "leaves", assets );

	levels[1] = std::make_unique<Level>( 1.6, true );
	// initBackgroundSprite( levels[1]->objects[0].emplace_back( sf::Sprite( *assets.get( "full" ) ) ), window_data, "", assets );
	initBackgroundSprite( levels[1]->objects[10].emplace_back( sf::Sprite( *assets.get( "receiver" ) ) ), window_data, "", assets );

	while ( window.isOpen() )
	{
		float dt = dt_clock.restart().asSeconds();


		if (sf::Keyboard::isKeyPressed( sf::Keyboard::Key::G ) )
		{
			curr_level = 1;
			changeLevel( curr_level, 'l', window_data, player );
		}
		if (sf::Keyboard::isKeyPressed( sf::Keyboard::Key::P ) )
		{
			curr_level = 0;
			changeLevel( curr_level, 'r', window_data, player );
		}


		handleEvents( window, player );

		player.update( *levels[curr_level], dt );

	

		window.clear( sf::Color( 205, 155, 55 ) );



		for ( int z = 0; z <= 10; z++ )
		{
			std::vector<sf::Sprite*> sprites_to_draw;
			for (auto& s : levels[curr_level]->objects[z])
				sprites_to_draw.emplace_back( &s );

			if ( z != player.player_z )
			{
				for ( auto s : sprites_to_draw )
					window.draw( *s );
			}
			else
			{
				sprites_to_draw.emplace_back( &player.player_sprite );

				std::sort( sprites_to_draw.begin(), sprites_to_draw.end(), [](sf::Sprite* a, sf::Sprite* b){
					return getSpriteBorder( *a, 'b' ) < getSpriteBorder( *b, 'b' );
				});	

				player.drawFootprints( window );

				for ( auto s : sprites_to_draw )
					window.draw( *s );
			}
		}



		// window.draw( border_bar );
		// border_bar.setPosition( { static_cast<float>( window_data.window_view.getSize().x * (7./8) ), 0 } );
		// window.draw( border_bar );
		// border_bar.setPosition( { 0, 0 } );



		window.display();
	}
}

