#include "asset_manager.hpp"
#include <iostream>

AssetManager::AssetManager()
{
	textures["receiver"] = sf::Texture( "assets/background_receiver.png" );
	textures["window"] = sf::Texture( "assets/background_window.png" );
	textures["pot"] = sf::Texture( "assets/background_pot.png" );
	textures["base"] = sf::Texture( "assets/background_base.png" );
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
