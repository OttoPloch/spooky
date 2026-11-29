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

	positions["bush"] = { static_cast<float>( 1726./4000 * window_data.frame.size.x ), static_cast<float>( 1732./3000 * window_data.frame.size.y ) };
	positions["leaves"] = { static_cast<float>( 636./4000 * window_data.frame.size.x ), static_cast<float>( 2148./3000 * window_data.frame.size.y ) };

	for ( auto& p : positions )
		p.second.x += window_data.frame.position.x;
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

