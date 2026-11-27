#include <SFML/Graphics.hpp>
#include <iostream>

sf::VideoMode video_mode( { 400, 300 } );
std::string window_title = "does it need a title?";
sf::State window_state = sf::State::Windowed;
sf::View window_view( sf::FloatRect( { 0, 0 }, { 1920, 1080 } ) );

void setSpriteSize( sf::Sprite& sprite, sf::Vector2f desired_size )
{
	sf::Vector2f curr_size = sprite.getGlobalBounds().size;

	sprite.setScale( { desired_size.x / curr_size.x, desired_size.y / curr_size.y } );
}

void handleEvents( sf::RenderWindow& window)
{
	while ( const std::optional event = window.pollEvent() )
	{
		if ( event->is<sf::Event::Closed>() )
			window.close();
		if ( const auto resized = event->getIf<sf::Event::Resized>() )
			// window.setView( sf::View( sf::FloatRect( { 0, 0 }, static_cast<sf::Vector2f>( window.getSize() ) ) ) );
			window.setView( window_view );
		if ( const auto keyPressed = event->getIf<sf::Event::KeyPressed>() )
		{
			if ( keyPressed->code == sf::Keyboard::Key::F11 )
			{
				if ( window_state == sf::State::Windowed ) window_state = sf::State::Fullscreen;
				else window_state = sf::State::Windowed;

				window.create( video_mode, window_title, window_state );
			}
		}
	}

}

int main()
{
	sf::RenderWindow window( video_mode, window_title, window_state );
	window.setView( window_view );
	
	sf::Texture background_texture("assets/background.jpg");
	sf::Sprite background(background_texture);
	setSpriteSize( background, { static_cast<float>( window_view.getSize().y*(4./3) ), window_view.getSize().y } );
	background.setPosition( { static_cast<float>( ( window_view.getSize().x - background.getGlobalBounds().size.x ) / 2. ), 0 } );

	while ( window.isOpen() )
	{
		handleEvents( window );
		
		window.clear();

		window.draw(background);

		window.display();
	}
}
