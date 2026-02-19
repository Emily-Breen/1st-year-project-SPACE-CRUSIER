 
#include "Missle.h"

#include <iostream>

Missle::Missle()
{
	loadImages();
	m_active = true;
	speed = 6;
	direction;
	imageSize = 64;
	sf:: Vector2f m_Velocity { 5.0f,0.0f };
}

void Missle::loadImages()
{
	if (!m_MissleTextureSouth.loadFromFile("ASSETS/IMAGES/Missle_Down.png"))
	{
		std::cout << "error with image";
	}
	if (!m_MissleTextureNorth.loadFromFile("ASSETS/IMAGES/Missle_Up.png"))
	{
		std::cout << "error with image";
	}
	if (!m_MissleTextureWest.loadFromFile("ASSETS/IMAGES/Missle_Left.png"))
	{
		std::cout << "error with image";
	}
	if (!m_MissleTextureEast.loadFromFile("ASSETS/IMAGES/Missle_Right.png"))
	{
		std::cout << "error with image";
	}
	m_MissleSprite.setTexture(m_MissleTextureSouth);
	m_MissleSprite.setPosition(missleLocation);


}

sf::Sprite Missle::getBody()
{
	return m_MissleSprite;
}

void Missle::moveMissle()
{
	
	sf::Vector2f pos(m_MissleSprite.getPosition());  // get the current position

	if (direction == NORTH)
	{
		pos.y = pos.y - speed; // move north
		
	}
    if (direction == SOUTH)
	{
		pos.y = pos.y + speed;
		
	}
	if (direction == EAST)
	{
		pos.x = pos.x + speed;
		
	}
    if (direction == WEST)
	{
		pos.x = pos.x - speed;
		
	}

	m_MissleSprite.setPosition(pos);  // set to the new position
}



void Missle::setPosition(sf::Vector2f& t_player) // sets the position of the missle 
{
	m_MissleSprite.setPosition(t_player.x +20,t_player.y + 20);

}

void Missle::setMissleTexture(int t_direction) // checks the direction of the missle and assigns the correct texture
{
	switch (t_direction)
	{
	case 1:
		m_MissleSprite.setTexture(m_MissleTextureWest);// move west
		direction = WEST;
		break;
	case 2:
		m_MissleSprite.setTexture(m_MissleTextureEast);
		direction = EAST;
		break;
	case 3:
		m_MissleSprite.setTexture(m_MissleTextureNorth);
		direction = NORTH;
		break;
	case 4:
		m_MissleSprite.setTexture(m_MissleTextureSouth);
		direction = SOUTH;
		break;
	default:

		break;
	}
}



sf::Vector2f Missle::getPosition() // gets the position of the missle on screen
{
	sf::Vector2f missleLocation = m_MissleSprite.getPosition();
	return missleLocation;
}

void Missle::isActive() // bool if missle is active
{
	m_fired = true;
}

void Missle::isNotActive() // bool if missle is not active
{
	m_fired = false;
}

int Missle::getDamage() // returns damage
{
	return 1;
}

int Missle::getDirection() // gets the missle direction
{
	
	return direction;
}

bool Missle::getFired() // gets if the missle has fired
{
	return m_fired;
}

bool Missle::notFired()
{
	return m_fired;
}


void Missle::checkBoundaryCollision(sf::Vector2f t_missleLocation)
{
	if (t_missleLocation.x < 0.0f || t_missleLocation.x > SCREEN_WIDTH - imageSize)
	{
		isNotActive();
	}
	if (t_missleLocation.y < 0.0f || t_missleLocation.y > SCREEN_HEIGHT - imageSize)
	{
		isNotActive();
	}
}
