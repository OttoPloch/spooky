#pragma once
#include <unordered_map>
#include <SFML/Graphics.hpp>

class AssetManager
{
public:
	AssetManager();

	sf::Texture* get( std::string path );
private:
	std::unordered_map<std::string, sf::Texture> textures;
};
