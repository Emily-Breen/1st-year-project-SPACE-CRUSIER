#pragma once
#include "SFML/Graphics.hpp" 
# include "Globals.h"
#include "Player.h"
class Missle
{
	sf::Sprite m_MissleSprite;
	sf::Texture m_MissleTextureNorth;
	sf::Texture m_MissleTextureSouth;
	sf::Texture m_MissleTextureEast;
	sf::Texture m_MissleTextureWest;
	int imageSize; // image size of sprite
	int speed;
	int direction = SOUTH;
	bool m_active;
	bool m_fired{ false };
	sf::Vector2f m_Velocity;
	sf::Vector2f missleLocation{ 700.0f,650.0f }; //starting location of sprite

public:
	Missle();
	void loadImages();
	sf::Sprite getBody();
	void moveMissle();
	void setPosition(sf::Vector2f& t_player);
	void setMissleTexture(int t_direction);
	sf::Vector2f getPosition();
	void isActive();
	void isNotActive();
	int getDamage();
	int getDirection();
	bool getFired();
	bool notFired();
	void checkBoundaryCollision(sf::Vector2f t_missleLocation);
	
	
};

