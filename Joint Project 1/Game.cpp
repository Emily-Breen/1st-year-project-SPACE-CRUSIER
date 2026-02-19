// Name: 
// Login: 
// Date: 
// Approximate time taken: 
//---------------------------------------------------------------------------
// Project description: TEMPLATE
// ---------------------------------------------------------------------------
// Known Bugs:
// ?

//////////////////////////////////////////////////////////// 
// include correct library file for release and debug versions
//////////////////////////////////////////////////////////// 

#ifdef _DEBUG 
#pragma comment(lib,"sfml-graphics-d.lib") 
#pragma comment(lib,"sfml-audio-d.lib") 
#pragma comment(lib,"sfml-system-d.lib") 
#pragma comment(lib,"sfml-window-d.lib") 
#pragma comment(lib,"sfml-network-d.lib") 
#else 
#pragma comment(lib,"sfml-graphics.lib") 
#pragma comment(lib,"sfml-audio.lib") 
#pragma comment(lib,"sfml-system.lib") 
#pragma comment(lib,"sfml-window.lib") 
#pragma comment(lib,"sfml-network.lib") 
#endif 
#pragma comment(lib,"opengl32.lib") 
#pragma comment(lib,"glu32.lib")




#include "Game.h"   // include Game header file


int main()
{
	Game aGame;
	aGame.loadContent();
	aGame.run();

	return 0;
}

Game::Game() : window(sf::VideoMode(static_cast<int>(SCREEN_WIDTH), static_cast<int>(SCREEN_HEIGHT)), "SpaceShip Game", sf::Style::Default)
// Default constructor
{


}

void Game::loadContent()
// Load the font file & setup the message string
{
	if (!m_backgroundTexture.loadFromFile("ASSETS/IMAGES/background.png"))
	{
		std::cout << "error with font file file";
	}

	m_backgroundSprite.setTexture(m_backgroundTexture);
	

	if (!m_font.loadFromFile("ASSETS/FONTS/spaceAge.ttf"))
	{
		std::cout << "error with png file";
	}

	// set up the message string 
	m_LivesMessage.setFont(m_font);  // set the font for the text
	m_LivesMessage.setCharacterSize(30); // set the text size
	m_LivesMessage.setFillColor(sf::Color::White); // set the text colour
	m_LivesMessage.setPosition(10, 10);  // its position on the screen
	m_LivesMessage.setString("Lives: ");// message to be displayed on screen
	
	m_ScoreMessage.setFont(m_font);  // set the font for the text
	m_ScoreMessage.setCharacterSize(30); // set the text size
	m_ScoreMessage.setFillColor(sf::Color::White); // set the text colour
	m_ScoreMessage.setPosition(1250, 10);  // its position on the screen
	m_ScoreMessage.setString("Score: ");// message to be displayed on screen

	if (!m_mainMenuBackground.loadFromFile("ASSETS/IMAGES/mainmenu.png"))
	{
		std::cout << "error with png file";
	}

	m_mainMenuSprite.setTexture(m_mainMenuBackground);
	
	
	if (!m_MMFont.loadFromFile("ASSETS/FONTS/terminator.ttf"))
	{
		std::cout << "error with font file file";
	}

	m_MainMenuMessage.setFont(m_font); // set Font
	m_MainMenuMessage.setCharacterSize(30); // set the text size
	m_MainMenuMessage.setFillColor(sf::Color::White); // set the text colour
	m_MainMenuMessage.setPosition(500, 650);  // its position on the screen


	if (!m_GameOverTexture.loadFromFile("ASSETS/IMAGES/gameover.png"))
	{
		std::cout << "error with png file";
	}
	m_GameOverSprite.setTexture(m_GameOverTexture);
   
	if (!m_GOFont.loadFromFile("ASSETS/FONTS/terminator.ttf"))
	{
		std::cout << "error with font file file";
	}
	m_GameOverMessage.setFont(m_GOFont);
	m_GameOverMessage.setCharacterSize(30);
	m_GameOverMessage.setFillColor(sf::Color::White);
	m_GameOverMessage.setPosition(850, 500);

	m_GameOverMessageII.setFont(m_GOFont);
	m_GameOverMessageII.setCharacterSize(30);
	m_GameOverMessageII.setFillColor(sf::Color::White);
	m_GameOverMessageII.setPosition(50, 500);

	m_GameOverScoreMessage.setFont(m_GOFont);
	m_GameOverScoreMessage.setCharacterSize(30);
	m_GameOverScoreMessage.setFillColor(sf::Color::Cyan);
	m_GameOverScoreMessage.setPosition(500, 650);
}

void Game::initialiseArrays()
{
	
	enemyTwoArray[0].enemyTwoSetPosition(400, 100);
	enemyTwoArray[1].enemyTwoSetPosition(700, 100);
	enemyTwoArray[2].enemyTwoSetPosition(1000, 100);
}









void Game::run()
// This function contains the main game loop which controls the game. 
{
	initialiseArrays();

	srand((int)time(nullptr)); // set the seed once

	sf::Time timePerFrame = sf::seconds(1.0f / 60.0f);

	sf::Time timeSinceLastUpdate = sf::Time::Zero;

	// the clock object keeps the time.
	sf::Clock clock;


	for (int index = 0; index < MAX_ENEMIES_ONE; index++) //have the x5 enemies spawn
	{
		if (enemyOneArray[index].isAlive() == true)
		{
			enemyOneArray[index].randomiseEnemyOnePosition();
			
		}
	
	}

	clock.restart();
	
	
	while (window.isOpen())
	{
		// check if the close window button is clicked on
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
			if (event.type == sf::Event::KeyPressed)
			{
				processKeyPresses(event);
			}
		}

		//get the time since last update and restart the clock
		timeSinceLastUpdate += clock.restart();

		//update every 60th of a second
		//only when the time since last update is greater than 1/60 update the world.
		if (timeSinceLastUpdate > timePerFrame)
		{
			update();
			draw();

			// reset the timeSinceLastUpdate to 0 
			timeSinceLastUpdate = sf::Time::Zero;
	
		}
	}  // end while loop

}

void Game::update()
// This function takes the keyboard input and updates the game world
{
	if (m_state == Gamestate::MAIN_MENU)
	{
       m_MainMenuMessage.setString("Press Enter to play");
	   
	   if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter))
	   {
		   m_state = Gamestate::GAME_PLAY;
	   }
	}
	else if (m_state == Gamestate::GAME_PLAY)
	{
		// get keyboard input
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
		{
			playerShip.moveUp(); //moves player object up
			playerShip.keepOnScreen(); // keeps player sprite onscreen

		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
		{
			playerShip.moveLeft(); //moves player object left
			playerShip.keepOnScreen(); // keeps player sprite onscreen
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
		{
			playerShip.moveDown(); //moves player object down
			playerShip.keepOnScreen(); // keeps player sprite onscreen
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
		{
			playerShip.moveRight(); //moves player object right
			playerShip.keepOnScreen(); // keeps player sprite onscreen
		}

		if (missle.getFired() == true)
		{
			missle.moveMissle();
			missle.checkBoundaryCollision(missle.getPosition());


			for (int index = 0; index < MAX_ENEMIES_ONE; index++)
			{
				if (enemyOneArray[index].isAlive() == true)
				{
					if (enemyOneArray[index].checkEnemyOnePewPew(missle.getBody()) == true)
					{
						missle.isNotActive();
						enemyOneArray[index].enemyDeath();
						hitCounter++;
					}
				}
			}
			for (int index = 0; index < MAX_ENEMIES_TWO; index++)
			{
				if (enemyTwoArray[index].enemyTwoIsAlive() == true)
				{
					if (enemyTwoArray[index].checkEnemyTwoPewPew(missle.getBody()) == true)
					{
						missle.isNotActive();
						enemyTwoArray[index].enemyTwoDeath();
						hitCounter++;
					}
				}
			}
		}
		for (int index = 0; index < MAX_ENEMIES_ONE; index++)// for loop for when the enemy alive stat is set to false it respawns the enemy one 
		{
			if (enemyOneArray[index].isAlive() == false)
			{
				enemyOneArray[index].enemyOneRespawn();
			}
		}
		for (int index = 0; index < MAX_ENEMIES_TWO; index++) // for loop for when the enemy alive stat is set to false it respawns the enemy two
		{
			if (enemyTwoArray[index].enemyTwoIsAlive() == false)
			{
				enemyTwoArray[index].enemyTwoRespawn();
			}
		}
		for (int index = 0; index < MAX_ENEMIES_ONE; index++) //have the x5 enemies move toward player, calls the collision function between player and enemy two and the collision between the missile and the enemy two
		{
			if (enemyOneArray[index].isAlive() == true)
			{
				enemyOneArray[index].moveTowardPlayer(playerShip.getBody());
				collisionDetection();
				enemyOneArray[index].checkEnemyOnePewPew(missle.getBody());
			}
		}

		for (int index = 0; index < MAX_ENEMIES_TWO; index++) //have x3 enemies move on screen, calls the collision function between player and enemy two and the collision between the missile and the enemy two
		{
			if (enemyTwoArray[index].enemyTwoIsAlive() == true)
			{
				enemyTwoArray[index].enemyTwoMove();
				collisionDetection();
				enemyTwoArray[index].checkEnemyTwoPewPew(missle.getBody());
			}

		}
	}
	else if (livesCounter <=0)
	{
	   m_state = Gamestate::GAMEOVER;
	   m_GameOverMessage.setString("Press T to try again!");

	  if (sf::Keyboard::isKeyPressed(sf::Keyboard::T))
	  {
		  m_state = Gamestate::GAME_PLAY;
		  livesCounter = 5;
		  hitCounter = 0;
		  playerShip.setPosition();
		  
	  }
	  m_GameOverMessageII.setString("Press M for Main Menu");
	  if (sf::Keyboard::isKeyPressed(sf::Keyboard::M))
	  {
		  m_state = Gamestate::MAIN_MENU;
		  livesCounter = 5;
		  hitCounter = 0;
		  playerShip.setPosition();

	  }
	}
	
}

void Game::draw()
// This function draws the game world
{
	// Clear the screen and draw your game sprites
	window.clear(sf::Color::White);
	if (m_state == Gamestate::MAIN_MENU)
	{
		window.draw(m_mainMenuSprite);
		window.draw(m_MainMenuMessage);
		m_MainMenuMessage.setString("Press Enter to play");
	}
	else if (m_state == Gamestate::GAME_PLAY)
	{
		m_ScoreMessage.setString("Score: " + std::to_string(hitCounter));// message to be displayed on screen
		m_LivesMessage.setString("Lives: " + std::to_string(livesCounter));// message to be displayed on screen

		window.draw(m_backgroundSprite); // adds background
		window.draw(m_LivesMessage); // write message to the screen
		window.draw(m_ScoreMessage);// write message to the screen
		window.draw(playerShip.getBody()); //draws object on screen

		if (missle.getFired() == true) //if it doesnt fire it doesnt draw the sprite
		{
			window.draw(missle.getBody());
		}

		for (int index = 0; index < MAX_ENEMIES_ONE; index++) // one draws the enemy one sprite if the bool is true
		{
			if (enemyOneArray[index].isAlive() == true)
			{
				window.draw(enemyOneArray[index].getBody());
			}
		}

		for (int index = 0; index < MAX_ENEMIES_TWO; index++)  // one draws the enemy two sprite if the bool is true
		{
			if (enemyTwoArray[index].enemyTwoIsAlive() == true)
			{
				window.draw(enemyTwoArray[index].getBody());
			}

		}

	}
	else if (m_state == Gamestate::GAMEOVER)
	{
		window.draw(m_GameOverSprite);
		window.draw(m_GameOverMessage);
		window.draw(m_GameOverMessageII);
		window.draw(m_GameOverScoreMessage);

		m_GameOverScoreMessage.setString("Your score was " + std::to_string(hitCounter));// message to be displayed on screen
	}
	window.display();
}
void Game::processKeyPresses(sf::Event t_event)
{
	if (sf::Keyboard::Space == t_event.key.code)
	{

		if (missle.getFired() == false)
		{
			missle.isActive();
			missle.setPosition(playerShip.getPosition());
			missle.setMissleTexture(playerShip.getDirection());

		}

	}
}

bool Game::collisionDetection() // checks if an intersection occurs between player and enemies
{
	for (int index = 0; index < MAX_ENEMIES_ONE; index++)
	{

		sf::FloatRect playerRec, enemyRecOne;

		bool collision = false;

		playerRec = playerShip.getBody().getGlobalBounds();

		if (enemyOneArray[index].isAlive()) // if true

		{

			enemyRecOne = enemyOneArray[index].getBody().getGlobalBounds();

			if (playerRec.intersects(enemyRecOne))

			{   collision = true;
				enemyOneArray[index].enemyDeath();
				hitCounter++;
				livesCounter--;
				
				if (livesCounter <= 0)
				{
					m_state = Gamestate::GAMEOVER;
					
				}
			}
			
		}
		
	}

	for (int index = 0; index < MAX_ENEMIES_TWO; index++)
	{
		sf::FloatRect playerRec, enemyRecTwo;
		bool collision = false;
		playerRec = playerShip.getBody().getGlobalBounds();

		if (enemyTwoArray[index].enemyTwoIsAlive()) // if true
		{
			enemyRecTwo = enemyTwoArray[index].getBody().getGlobalBounds();
			
			if (playerRec.intersects(enemyRecTwo))

			{
				collision = true;
				
				enemyTwoArray[index].enemyTwoDeath();
				hitCounter++;
				livesCounter--;
				
				if (livesCounter <= 0)
				{
					m_state = Gamestate::GAMEOVER;
					
				}

			}
		}
	}
	return false;
}

