#include "EnemyOne.h"

#include <iostream>


EnemyOne::EnemyOne() // default constructor
{
	loadImages();

	speed = 2;
    direction = SOUTH;
	alive = true;

}

void EnemyOne::loadImages()
{
	if (!enemyOnetextureSouth.loadFromFile("ASSETS/IMAGES/enemyOne_Down.png"))
	{
		std::cout << "error with image";
	}
	//sets texture to enemy sprite
	enemyOneSprite.setTexture(enemyOnetextureSouth); // sets the enemy texture
	enemyOneSprite.setScale(1.5,1.5); // scales the image up to be seen more clearly
    enemyOneSprite.setPosition(m_EnemyLocation); // sets player location

	
}

void EnemyOne::moveTowardPlayer(sf::Sprite t_player) // function to have the enemy move toward the player
{

	sf::Vector2f playerPos = t_player.getPosition(); //gets the player position 
	sf::Vector2f enemyWorkerPos = enemyOneSprite.getPosition(); // gets the enemyone position
	if (playerPos.x > enemyWorkerPos.x)
	{
		enemyWorkerPos.x += speed;
		
	}
	if (playerPos.x < enemyWorkerPos.x)
	{
		enemyWorkerPos.x -= speed;
		
	}
	if (playerPos.y > enemyWorkerPos.y)
	{
		enemyWorkerPos.y +=speed;
		
	}
	if (playerPos.y < enemyWorkerPos.y)
	{
		enemyWorkerPos.y -= speed;
		
	}
	enemyOneSprite.setPosition(enemyWorkerPos); //sets it to the enemies current location

	
}

void EnemyOne::enemyDeath()
{
	enemyOnehealth = 0;
	alive = false;
	std::cout << "Dead";
	isPewed = false;
	
}

void EnemyOne::enemyShoot()
{
	
}

void EnemyOne::randomiseEnemyOnePosition()
{
	float posx = rand() % 2000 + 1;
	float posy = rand() % 1000 + 1;

	enemyOneSprite.setPosition(posx, posy);
}



void EnemyOne::enemyOneRespawn()
{
	if (respawnClock.getElapsedTime().asSeconds() > 2.0f)
	{
		isPewed = false;
		alive = true;
		randomiseEnemyOnePosition();
	}

}

bool EnemyOne::isAlive()
{
	return alive;
}

void EnemyOne::getEnemyOneHealth(int t_health)
{
	enemyOnehealth = 1;
	t_health = enemyOnehealth;
}

bool EnemyOne::checkEnemyOnePewPew(sf::Sprite t_missleSprite)
{
	if (t_missleSprite.getGlobalBounds().intersects(enemyOneSprite.getGlobalBounds()))
	{
		isPewed = true;
		respawnClock.restart();
		std::cout << "hit" << isPewed << std::endl;
		return true;
	}
	return false;
}





sf::Sprite EnemyOne::getBody() // gets the body of the sprite
{
	return enemyOneSprite;
}






