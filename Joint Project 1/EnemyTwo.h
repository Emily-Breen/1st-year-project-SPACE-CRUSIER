#pragma once
#include "SFML/Graphics.hpp" 
# include "Globals.h"
class EnemyTwo
{
	sf::Sprite enemyTwoSprite; //Sprite for enemy one (worker)
	
	sf::Texture enemyTwotextureSouth; // the texture for enemy facing south - only need one as it never changes its facing

	int speed;
	int direction;
	int enemyTwohealth;

	sf::Vector2f m_EnemyTwoVelocity;
	sf::Vector2f m_EnemyTwoLocation;
	
	bool alive;
	bool isPewed;
	sf::Clock respawnClock;
	float timeValue;

   public:
	       EnemyTwo();
	  void loadImages();
	  sf::Sprite getBody(); //gets body of player
	  void enemyTwoSetPosition();
	  void enemyTwoSetPosition(int posX, int posY);
	  void enemyTwoMove();
	  void enemyTwoDeath();
	  void enemyTwoShoot();
	  void enemyTwoRespawn();
	  bool enemyTwoIsAlive();
	  void getEnemyTwoHealth(int t_health);
	  bool checkEnemyTwoPewPew(sf::Sprite t_missleSprite);
	 
	 
};

