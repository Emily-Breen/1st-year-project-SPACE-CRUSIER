#pragma once
#include "SFML/Graphics.hpp" 
# include "Globals.h"
#include "Player.h"
#include <time.h>
class EnemyOne
{
	sf::Sprite enemyOneSprite; //Sprite for enemy one (worker)
	sf::Texture enemyOnetextureNorth; // the texture for enemy facing north
	sf::Texture enemyOnetextureSouth; // the texture for enemy facing south
	sf::Texture enemyOnetextureEast; // the texture for enemy facing east
	sf::Texture enemyOnetextureWest; // the texture for enemy facing west

	int speed;
	
	int direction;
	int enemyOnehealth;
	sf::Vector2f m_EnemyLocation{ -100.0f, -100.0f };
	
	bool alive;
	bool isPewed;
	Player playerSprite;

	sf::Clock respawnClock;
	float timeValue;

  public:

	EnemyOne(); //default constructor for EnemyOne
	void loadImages();
	sf::Sprite getBody(); //gets body of player
	
	void moveTowardPlayer(sf::Sprite t_player); // moves toward player
	void enemyDeath();
	void enemyShoot();
	void randomiseEnemyOnePosition();
	void enemyOneRespawn();
	bool isAlive();
	void getEnemyOneHealth(int t_health);
	bool checkEnemyOnePewPew(sf::Sprite t_missleSprite);
	
	
	
};

