#pragma once
#include <SFML/Graphics.hpp>
class MainMenu
{
	sf::RenderWindow m_window;
	
	
	
	sf::Texture m_playButtonTexture;
    sf::Sprite m_playButtonSprite;
	


public:
	MainMenu();
	void loadImage();
	
};

