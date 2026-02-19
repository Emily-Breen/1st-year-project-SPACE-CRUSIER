

#include "Player.h"   // include Player header file
#include <iostream> 

// Player function definitions here



 Player::Player()
{
	loadImages(); // loads player sprite
	
	speed = 5; // sets speed to 5
	lives = 5; // sets lives to 5
	imageSize = 64; // image size to keep on screen
	direction = SOUTH; // sets the position to be default at south
	alive = true;
}

void Player::loadImages()
{
	//set up and loads the player sprite
	
	if (!textureWest.loadFromFile("ASSETS/IMAGES/Spaceship_left.png"))
	{
		std::cout << "error with font file";

	}

	if (!textureEast.loadFromFile("ASSETS/IMAGES/Spaceship_right.png"))
	{
		std::cout << "error with font file";
	}

	
	if (!textureNorth.loadFromFile("ASSETS/IMAGES/Spaceship_Up.png"))
	{
		std::cout << "error with font file";
	}


	if (!textureSouth.loadFromFile("ASSETS/IMAGES/Spaceship_down.png"))
	{
		std::cout << "error with font file";
	}
	
	//sets texture to player sprite
	playerSprite.setTexture(textureNorth);
	playerSprite.setTextureRect(sf::IntRect{ 0,0,100,100 }); //sets the rectangle


	playerSprite.setPosition(playerLocation); // sets player location
	
}

sf::Sprite Player::getBody()
{
	//returns the body of the sprite
	return playerSprite;
}


void Player::moveUp()
{
	//moves the player left by decrementing the y-axis value on the players position also changes sprite to face the direction it is moving 
	sf::Vector2f pos(playerSprite.getPosition());
	pos.y = pos.y - speed;
	playerSprite.setPosition(pos);
	direction = NORTH;
   playerSprite.setTexture(textureNorth);
	
}

void Player::moveDown()
{
	//moves the player left by decrementing the y-axis value on the players position also changes sprite to face the direction it is moving 
	sf::Vector2f pos(playerSprite.getPosition());
	pos.y = pos.y + speed;
	playerSprite.setPosition(pos);
	direction = SOUTH;
	playerSprite.setTexture(textureSouth);
}

void Player::moveRight()
{
	//moves the player left by decrementing the x-axis value on the players position also changes sprite to face the direction it is moving 
	sf::Vector2f pos(playerSprite.getPosition());
	pos.x = pos.x + speed;
	playerSprite.setPosition(pos);
	direction = EAST;
	playerSprite.setTexture(textureEast);
}

void Player::moveLeft()
{
	//moves the player left by decrementing the x-axis value on the players position also changes sprite to face the direction it is moving 
	sf::Vector2f pos(playerSprite.getPosition());
	pos.x = pos.x - speed;
	playerSprite.setPosition(pos);
	direction = WEST;
	playerSprite.setTexture(textureWest);

}

void Player::keepOnScreen()
{
	
	playerLocation = playerSprite.getPosition(); // gets the player position
	
	//if statement that doesnt let the player sprite go off screen on both x and y axis
	if (playerLocation.x < 0.0f) 
	{
		playerLocation.x = 0.0f;
	}
	if (playerLocation.x > SCREEN_WIDTH-imageSize)
	{
		playerLocation.x = SCREEN_WIDTH- imageSize;
	}
	if (playerLocation.y < 0.0f)
	{
		playerLocation.y = 0.0f;
	}

	if (playerLocation.y > SCREEN_HEIGHT- imageSize)
	{
		playerLocation.y = SCREEN_HEIGHT- imageSize;
		
	}
	playerSprite.setPosition(playerLocation); //sets it to the players current location
}

int Player::decreaseLives(int value)
{
	lives = lives - value;
	return lives;
}


void Player::playerDeath() // sets the player lives to 0
{
	lives = 0;
	alive = false;
	std::cout << "RIP :(";
}

void Player::setPosition()
{
	sf::Vector2f playerLocation{ 700.0f,650.0f };
	playerSprite.setPosition(playerLocation);
	playerSprite.setTexture(textureNorth);
}

sf::Vector2f Player::getPosition() // sets up a get position function to use in enemyone.cpp
{
	sf::Vector2f playerLocation = playerSprite.getPosition();
	return playerLocation;
}

int Player::getDirection() // gets the direction of the player
{
	return direction;
}



bool Player::isAlive()
{
	return alive;
}

void Player::reset()
{
	
	setPosition();
}






