#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/ConvexShape.hpp>
#include <SFML/Window/Mouse.hpp>
#include <iostream>
#include "player.hpp"
#include "utils.hpp"
#include "game_data.hpp"
#include "asset_manager.hpp"
#include <algorithm>
#include "random.hpp"

#define CUTE_C2_IMPLEMENTATION
#include "cute_c2.h"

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

void handleEvents( sf::RenderWindow& window, Player& player, bool& draw_debug, bool& edit_mode, bool& clicked, std::vector<sf::CircleShape>& edit_points )
{
	while ( const std::optional event = window.pollEvent() )
	{
		if ( event->is<sf::Event::Closed>() )
			window.close();
		if ( const auto resized = event->getIf<sf::Event::Resized>() )
			window.setView( window_data.window_view );
		if ( const auto keyPressed = event->getIf<sf::Event::KeyPressed>() )
		{
			if ( !window.hasFocus() )
				continue;

			if ( keyPressed->code == sf::Keyboard::Key::F11 )
			{
				if ( window_data.window_state == sf::State::Windowed ) window_data.window_state = sf::State::Fullscreen;
				else window_data.window_state = sf::State::Windowed;

				sf::VideoMode used_vm = window_data.video_mode;
				if ( window_data.window_state == sf::State::Fullscreen ) used_vm = sf::VideoMode::getDesktopMode();

				window.create( used_vm, window_data.window_title, window_data.window_style, window_data.window_state );
				window.setFramerateLimit( 60 );
			}
			else if ( keyPressed->code == sf::Keyboard::Key::F1 )
				// FOR DEBUG PURPOSES
				draw_debug = !draw_debug;
			else if ( keyPressed->code == sf::Keyboard::Key::F2 )
			{
				if ( draw_debug )
					edit_mode = !edit_mode;
			}
			else if ( keyPressed->code == sf::Keyboard::Key::Backspace )
			{
				if ( edit_points.size() > 0 )
					edit_points.pop_back();
			}
			else if ( keyPressed->code == sf::Keyboard::Key::Escape )
			{
				window.close();
			}
			else if ( keyPressed->code == sf::Keyboard::Key::LShift )
			{
        player.boost();
			}
      else if ( keyPressed->code == sf::Keyboard::Key::C )
      {
        // FOR DEBUG PURPOSES
        player.debug_ignore_collisions = !player.debug_ignore_collisions;
      }
		}
		if ( window.hasFocus() && event->is<sf::Event::MouseButtonPressed>() )
		{
			clicked = true;
		}	
	}
}

int main()
{
	sf::Clock dt_clock;
  Random random;

	window_data.video_mode = sf::VideoMode( { 1600, 900 } );
	window_data.window_title = "does it need a title?";
	window_data.window_style = sf::Style::Default;
	window_data.window_state = sf::State::Windowed;
	window_data.window_view = sf::View( sf::FloatRect( { 0, 0 }, { 1920, 1080 } ) );
	window_data.frame = sf::FloatRect( { window_data.window_view.getSize().x * (1.f/8), 0 }, { window_data.window_view.getSize().y*(4.f/3), window_data.window_view.getSize().y } );

	sf::RenderWindow window( window_data.video_mode, window_data.window_title, window_data.window_style, window_data.window_state );
	window.setView( window_data.window_view );
	window.setFramerateLimit( 60 );

	AssetManager assets( window_data );

	// sf::RectangleShape border_bar( { window_data.window_view.getSize().x * (1.f/8) ), window_data.window_view.getSize().y } );
	// border_bar.setFillColor( sf::Color::Black );
	// border_bar.setPosition( { 0, 0 } );

	Player player( window_data, random );

	// FOR DEBUG PURPOSES
	bool draw_debug = false;

	bool edit_mode = false;
	std::vector<sf::CircleShape> edit_points;

	int curr_level = 0;

	levels[0] = std::make_unique<Level>( 2.6, true );
	initBackgroundSprite( levels[0]->objects[0].emplace_back( sf::Sprite( *assets.get( "full" ) ) ), window_data, "", assets );	
	initBackgroundSprite( levels[0]->objects[10].emplace_back( sf::Sprite( *assets.get( "receiver" ) ) ), window_data, "", assets );
	initBackgroundSprite( levels[0]->objects[10].emplace_back( sf::Sprite( *assets.get( "window" ) ) ), window_data, "", assets );
	initBackgroundSprite( levels[0]->objects[10].emplace_back( sf::Sprite( *assets.get( "pot" ) ) ), window_data, "", assets );
	initBackgroundSprite( levels[0]->objects[10].emplace_back( sf::Sprite( *assets.get( "pool" ) ) ), window_data, "", assets );
	initBackgroundSprite( levels[0]->objects[5].emplace_back( sf::Sprite( *assets.get( "bush" ) ) ), window_data, "bush", assets );
	initBackgroundSprite( levels[0]->objects[5].emplace_back( sf::Sprite( *assets.get( "leaves" ) ) ), window_data, "leaves", assets );
  initBackgroundSprite( levels[0]->objects[5].emplace_back( sf::Sprite( *assets.get( "bars" ) ) ), window_data, "bars", assets );
	levels[0]->colliders.push_back( LevelCollider( {
		{ 352.5, 1017 },
		{ 394.5, 1012.5 },
		{ 400.5, 1078.5 },
		{ 346.5, 1078.5 }
	} ) ); // RECEIVER
	levels[0]->colliders.push_back( LevelCollider( {
		{ 1677, 981 },
		{ 1536, 832.5 },
		{ 1683, 844.5 }
	} ) ); // POT WALL
	levels[0]->colliders.push_back( LevelCollider( {
		{ 1689, 756 },
		{ 1123.5, 705 },
		{ 981, 564 },
		{ 1743, 637.5 }
	} ) ); // FIELD
	levels[0]->colliders.push_back( LevelCollider( {
		{ 477, 826.5 },
		{ 522, 823.5 },
		{ 567, 798 }
	} ) ); // POOL POT
	levels[0]->colliders.push_back( LevelCollider( {
		{ 520.5, 814.5 },
		{ 538.5, 843 },
		{ 597, 850.5 },
		{ 702, 850.5 },
		{ 886.5, 808.5 },
		{ 939, 775.5 },
		{ 894, 693 }
	} ) ); // BIG BUSH
	levels[0]->colliders.push_back( LevelCollider( {
		{ 916.5, 750 },
		{ 997.5, 745.5 },
		{ 885, 696 }
	} ) ); // POOL CREVICE
	levels[0]->colliders.push_back( LevelCollider( {
		{ 973.5, 738 },
		{ 1012.5, 766.5 },
		{ 1074, 766.5 },
		{ 1107, 754.5 },
		{ 1056, 727.5 },
		{ 984, 703.5 }
	} ) ); // AVERAGE BUSH
	levels[0]->colliders.push_back( LevelCollider( {
		{ 1123.5, 700.5 },
		{ 1003.5, 657 },
		{ 1105.5, 645 }
	} ) ); // FIELD TWO
	levels[0]->colliders.push_back( LevelCollider( {
		{ 981, 703.5 },
		{ 889.5, 673.5 },
		{ 795, 681 },
		{ 651, 676.5 },
		{ 504, 694.5 },
		{ 604.5, 795 }
	} ) ); // POOL PT. ONE
	levels[0]->colliders.push_back( LevelCollider( {
		{ 447, 697.5 },
		{ 507, 693 },
		{ 598.5, 783 },
		{ 478.5, 820.5 }
	} ) ); // POOL PT. TWO
	levels[0]->colliders.push_back( LevelCollider( {
		{ 1009.5, 655.5 },
		{ 795, 621 },
		{ 913.5, 552 }
	} ) ); // BEHIND POOL PT. ONE
	levels[0]->colliders.push_back( LevelCollider( {
		{ 817.5, 616.5 },
		{ 766.5, 630 },
		{ 640.5, 642 },
		{ 547.5, 645 },
		{ 456, 655.5 },
		{ 228, 615 },
		{ 294, 526.5 }
	} ) ); // BEHIND POOL PT. TWO



	levels[1] = std::make_unique<Level>( 1.6, true );
	// initBackgroundSprite( levels[1]->objects[0].emplace_back( sf::Sprite( *assets.get( "full" ) ) ), window_data, "", assets );
	initBackgroundSprite( levels[1]->objects[10].emplace_back( sf::Sprite( *assets.get( "receiver" ) ) ), window_data, "", assets );



	while ( window.isOpen() )
	{
		bool clicked = false;
		float dt = dt_clock.restart().asSeconds();

		// TEMP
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
		///////

		handleEvents( window, player, draw_debug, edit_mode, clicked, edit_points );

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
		// border_bar.setPosition( { window_data.window_view.getSize().x * (7.f/8) ), 0 } );
		// window.draw( border_bar );
		// border_bar.setPosition( { 0, 0 } );


		// FOR DEBUG PURPOSES
		if ( draw_debug )
		{
			window.draw( player.debug_collider_shape );

			std::vector<LevelCollider>& level_colliders = levels[curr_level]->colliders;
			for( auto& c : level_colliders )
				window.draw( c.debug_collider_shape );

			if ( edit_mode )
			{
				if ( clicked )
				{
					sf::CircleShape circ( 5.f );
					circ.setOrigin( { 5.f, 5.f } );
					circ.setFillColor( sf::Color::Blue );

					sf::Vector2f mouse_view_position = static_cast<sf::Vector2f>( sf::Mouse::getPosition( window ) );
					mouse_view_position = { mouse_view_position.x / static_cast<float>( window.getSize().x ), mouse_view_position.y / static_cast<float>( window.getSize().y ) };
					mouse_view_position = { mouse_view_position.x * window_data.window_view.getSize().x, mouse_view_position.y * window_data.window_view.getSize().y };
					circ.setPosition( mouse_view_position );

					edit_points.emplace_back( circ );
				}

				for ( auto& c : edit_points )
					window.draw( c );	
			}
		}

		window.display();
	}

	if ( edit_points.size() > 0 )
	{
		std::cout << "\n\n{\n";

		for( auto itr = edit_points.begin(); itr != edit_points.end(); itr++ )
		{
			std::cout << "		{ " << itr->getPosition().x << ", " << itr->getPosition().y << " }";
			if (itr != edit_points.end() - 1 ) std::cout << ',';
			std::cout << '\n';
		}

		std::cout << "}\n\n";
	}
}

