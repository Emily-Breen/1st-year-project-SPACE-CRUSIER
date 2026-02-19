#include "EnemyTwo.h"
#include <iostream>

EnemyTwo::EnemyTwo()
{
	loadImages();
	
	sf::Vector2f m_EnemyTwoVelocity{ 0.6f,0.0f };
	speed = 5;
	enemyTwohealth = 50;
	direction = SOUTH;
	alive = true;
	
}

void EnemyTwo::loadImages()
{
	if (!enemyTwotextureSouth.loadFromFile("ASSETS/IMAGES/enemyTwo_Down.png"))
	{
		std::cout << "error with image";
	}
	//sets texture to enemy sprite
	enemyTwoSprite.setTexture(enemyTwotextureSouth); // sets the enemy texture
	enemyTwoSprite.setScale(2.0, 2.0); // scales the image up to be seen more clearly
	enemyTwoSprite.setPosition(m_EnemyTwoLocation); // sets player location
}

sf::Sprite EnemyTwo::getBody()
{
	return enemyTwoSprite;
}

void EnemyTwo::enemyTwoSetPosition()
{
	enemyTwoSprite.setPosition(400,100);
}

void EnemyTwo::enemyTwoSetPosition(int posX, int posY)
{
	enemyTwoSprite.setPosition(posX,posY);
}

void EnemyTwo::enemyTwoMove()
{
	
	const float LEFT_EDGE_X = 250.0f;
	const float RIGHT_EDGE_X = 1200.0f;
	
	if (enemyTwoIsAlive() == true)
	{


		if (m_EnemyTwoLocation.x < LEFT_EDGE_X)
		{
			m_EnemyTwoVelocity.x = speed;
			enemyTwoSprite.setScale(-2.f, 2.0f);
			enemyTwoSprite.setOrigin(52.0f, 0.0f);
		}
		if (m_EnemyTwoLocation.x > RIGHT_EDGE_X)
		{
		   
			m_EnemyTwoVelocity.x = -speed;
			enemyTwoSprite.setScale(2.0f, 2.0f);
			enemyTwoSprite.setOrigin(0.0f, 0.0f);
		}


		m_EnemyTwoLocation = enemyTwoSprite.getPosition();
		m_EnemyTwoLocation += m_EnemyTwoVelocity;

		enemyTwoSprite.setPosition(m_EnemyTwoLocation);
	}
}

void EnemyTwo::enemyTwoDeath()
{
	enemyTwohealth = 0;
	alive = false;
	std::cout << "Dead";
	isPewed = false;
}

void EnemyTwo::enemyTwoShoot()
{
}

void EnemyTwo::enemyTwoRespawn()
{
	if (respawnClock.getElapsedTime().asSeconds() > 2.0f)
	{
		isPewed = false;
		alive = true;
		enemyTwoSetPosition();
	
	}
}

bool EnemyTwo::enemyTwoIsAlive()
{
	return alive;
}

void EnemyTwo::getEnemyTwoHealth(int t_health)
{
	enemyTwohealth = 1;
	t_health = enemyTwohealth;
}

bool EnemyTwo::checkEnemyTwoPewPew(sf::Sprite t_missleSprite)
{
	if (t_missleSprite.getGlobalBounds().intersects(enemyTwoSprite.getGlobalBounds()))
	{
		isPewed = true;
		respawnClock.restart();
		std::cout << "hit" << isPewed << std::endl;
		return true;
	}
	return false;
}




