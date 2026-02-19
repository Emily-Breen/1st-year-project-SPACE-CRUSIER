#include "MainMenu.h"
#include <iostream>

MainMenu::MainMenu()
{
	loadImage();
}

void MainMenu::loadImage()
{
	if (!m_mainMenuBackground.loadFromFile("ASSETS/VIDEO/mainmenu.mp4"))
	{
		std::cout << "error with image";
	}
	//sets texture to enemy sprite
	m_mainMenuSprite.setTexture(m_mainMenuBackground); // sets the enemy texture
	
}


