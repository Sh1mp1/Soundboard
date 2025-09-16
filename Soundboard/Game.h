#pragma once
#include "Soundbox.h"

class Game
{
private:

	sf::Event event;
	float mouseWheelDelta;


	sf::RenderWindow* window;
	sf::View view;

	sf::Font font;

	sf::Clock dtClock;
	float dt;

	float gridSize;

	std::vector<Soundbox*> sounds;

	sf::Text inputText;
	std::string userInput = "";


	std::map<std::string, int> supportedKeys;

	//Initialize functions
	void initVariables();
	void initFont();
	void initGraphicsSettings();
	void initStateData();
	void initWindow();	
	void initStates();
	void initKeys();

public:
	Game();
	~Game();


	//Functions

	void run();
	void endGame();

	void updateDt();
	void pollEvents();

	void update();
	

	void render();
};
