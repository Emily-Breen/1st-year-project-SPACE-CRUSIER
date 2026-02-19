// Player class declaration
#pragma once
#include "SFML/Graphics.hpp" 
# include "Globals.h"
#include <time.h>

class Player
{
	
	float speed; // variable for speed of player
	int direction; // variable for the direction of the player
	int lives; // variable for lives
	int imageSize; // image size of sprite
	bool alive;
	
	

	sf::Vector2f playerLocation{ 700.0f,650.0f }; //starting location of sprite

	sf::Sprite playerSprite; //sprite for character
	sf::Texture textureNorth; // the texture for player facing north
    sf::Texture textureSouth; // the texture for player facing south
	sf::Texture textureEast; // the texture for player facing east
	sf::Texture textureWest; // the texture for player facing west

public:
	void loadImages(); //loads sprite
	Player(); //default constructor for player
	
	sf::Sprite getBody(); //gets body of player
	
	//methods to move player
	void moveUp();
	void moveDown();
	void moveRight();
	void moveLeft();
	void keepOnScreen();//method to keep player on screen
	int decreaseLives(int value);
    void playerDeath();
	void setPosition();
	sf::Vector2f getPosition();
	int getDirection();
    bool isAlive();
	void reset();
	
	
};