#include "asset_manager.hpp"
#include <iostream>

AssetManager::AssetManager( WindowData& window_data )
{
	textures["full"] = sf::Texture( "assets/background_full.jpg" );
	textures["receiver"] = sf::Texture( "assets/background_receiver.png" );
	textures["window"] = sf::Texture( "assets/background_window.png" );
	textures["pot"] = sf::Texture( "assets/background_pot.png" );
	textures["pool"] = sf::Texture( "assets/background_pool.png" );
	textures["bush"] = sf::Texture( "assets/background_bush.png" );
	textures["leaves"] = sf::Texture( "assets/background_leaves.png" );
  textures["bars"] = sf::Texture( "assets/background_bars.png" );

	positions["bush"] = { 1602.f, 1732.f };
	positions["leaves"] = { 636.f, 2148.f };
  positions["bars"] = { 578.f, 2060.f };

	for ( auto& p : positions )
  {
    p.second.x *= window_data.frame.size.x / 4000.f;
    p.second.y *= window_data.frame.size.y / 3000.f;
  
		p.second.x += window_data.frame.position.x;
  }
}

sf::Texture* AssetManager::get( std::string path )
{
	if ( textures.find( path ) == textures.end() )
	{
		std::cerr << "ERROR could not find texture in asset manager with path '" << path << "'.\n";
		return nullptr;
	}
	
	return &textures[path];
}

