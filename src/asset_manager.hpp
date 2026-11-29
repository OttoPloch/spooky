#pragma once
#include <unordered_map>
#include <SFML/Graphics.hpp>
#include "window_data.hpp"

class AssetManager
{
public:
	AssetManager( WindowData& window_data );

	sf::Texture* get( std::string path );

	std::unordered_map<std::string, sf::Vector2f> positions;
private:
	std::unordered_map<std::string, sf::Texture> textures;
};
