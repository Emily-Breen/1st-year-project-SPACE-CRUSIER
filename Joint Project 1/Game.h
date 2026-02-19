// Game class declaration
#pragma once

#include "SFML/Graphics.hpp" 
#include <iostream>
#include <cstdlib>  // include support for randomizing
#include <ctime>   // supports ctime function

#include "Globals.h"   // include Global header file
#include "Player.h"   // include Player header file
#include "EnemyOne.h"   // include enemyOne header file
#include "EnemyTwo.h"   // include enemyOne header file
#include "Missle.h"   // include enemyOne header file
#include "MainMenu.h"


enum class Gamestate
{
	MAIN_MENU,
	GAME_PLAY,
	GAMEOVER
};

class Game
{
	

	sf::RenderWindow window;

public:
	sf::Font m_font;  // font for writing text
	sf::Font m_MMFont;
	sf::Font m_GOFont;
	
	sf::Text m_LivesMessage;
	sf::Text m_ScoreMessage;
	sf::Text m_GameOverScoreMessage;
	sf::Text m_MainMenuMessage;
	sf::Text m_GameOverMessage;
	sf::Text m_GameOverMessageII;

	sf::Sprite m_backgroundSprite;
	sf::Texture m_backgroundTexture;
	
	sf::Texture m_mainMenuBackground;
	sf::Sprite m_mainMenuSprite;

	sf::Texture m_GameOverTexture;
	sf::Sprite m_GameOverSprite;

	Gamestate m_state = Gamestate::MAIN_MENU;

	Player playerShip; // object for player

	Missle missle;

	EnemyOne enemyOne; // object for enemy Worker
	EnemyOne enemyOneArray[MAX_ENEMIES_ONE]; // array for enemy one (worker)

	EnemyTwo enemyTwo;// object for enemy drudger
	EnemyTwo enemyTwoArray[MAX_ENEMIES_TWO];// array for enemy two (drudger)

	int m_gameMode;
	int direction;
	int hitCounter = 0;
	int livesCounter = 5;
	
	bool m_firing{ false };

	
	
    public:	  // declaration of member functions	
	Game(); // default constructor
	void	loadContent();
	void initialiseArrays();
	void	run();
	void	update();
	void	draw();
	void processKeyPresses(sf::Event t_event);
	bool collisionDetection();

	
	
};
