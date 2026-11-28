#pragma once

struct WindowData
{
	sf::VideoMode video_mode;
	std::string window_title;
	int window_style;
	sf::State window_state;
	sf::View window_view;

	sf::FloatRect frame;
}; 
