#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/ConvexShape.hpp>
#include <SFML/Window/Mouse.hpp>
#include <iostream>
#include "player.hpp"
#include "sprite_utils.hpp"
#include "game_data.hpp"
#include "asset_manager.hpp"
#include <algorithm>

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
	window_data.frame = sf::FloatRect( { window_data.window_view.getSize().x * (1.f/8), 0 }, { window_data.window_view.getSize().y*(4.f/3), window_data.window_view.getSize().y } );

	sf::RenderWindow window( window_data.video_mode, window_data.window_title, window_data.window_style, window_data.window_state );
	window.setView( window_data.window_view );
	window.setFramerateLimit( 60 );

	AssetManager assets( window_data );

	// sf::RectangleShape border_bar( { window_data.window_view.getSize().x * (1.f/8) ), window_data.window_view.getSize().y } );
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





	// TINY C2 STUFF
	sf::CircleShape circ( 50 );
	circ.setOrigin( { 50, 50 } );
	circ.setPosition(static_cast<sf::Vector2f>(sf::Mouse::getPosition(window)));
	circ.setFillColor(sf::Color::Transparent);
	circ.setOutlineColor(sf::Color(55, 255, 65));
	circ.setOutlineThickness(2);

	sf::ConvexShape conv;
	conv.setPointCount( 5 );
	conv.setPoint( 0, { 100, 100 } );
	conv.setPoint( 1, { 200, 100 } );
	conv.setPoint( 2, { 250, 200 } );
	conv.setPoint( 3, { 150, 200 } );
	conv.setPoint( 4, { 100, 150 } );
	conv.setFillColor(sf::Color::Transparent);
	conv.setOutlineColor(sf::Color(255, 155, 155));
	conv.setOutlineThickness(3);

	c2Circle c;
	c.p = {0, 0};
	c.r = 50;

	c2Poly poly;
	poly.count = 5;
	poly.verts[0] = SF_to_c2_vec(conv.getPoint(0));
	poly.verts[1] = SF_to_c2_vec(conv.getPoint(1));
	poly.verts[2] = SF_to_c2_vec(conv.getPoint(2));
	poly.verts[3] = SF_to_c2_vec(conv.getPoint(3));
	poly.verts[4] = SF_to_c2_vec(conv.getPoint(4));
	c2MakePoly(&poly);
    ////////////////



	while ( window.isOpen() )
	{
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

		handleEvents( window, player );

		player.update( *levels[curr_level], dt );





		// TINY C2 STUFF
		sf::Vector2f mouse_view_position = static_cast<sf::Vector2f>( sf::Mouse::getPosition( window ) );
		mouse_view_position = { mouse_view_position.x / static_cast<float>( window.getSize().x ), mouse_view_position.y / static_cast<float>( window.getSize().y ) };
		mouse_view_position = { mouse_view_position.x * window_data.window_view.getSize().x, mouse_view_position.y * window_data.window_view.getSize().y };

		c.p = SF_to_c2_vec( mouse_view_position );

		c2Manifold m;
		c2CircletoPolyManifold(c, &poly, NULL, &m);

		if ( m.count > 0 )
		{
			c.p.x -= m.n.x * m.depths[0];
			c.p.y -= m.n.y * m.depths[0];
		}

		circ.setPosition( { c.p.x, c.p.y } );
		////////////////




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



		// TINY C2 STUFF
		window.draw(conv);
		window.draw(circ);
		////////////////

		window.display();
	}
}

