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
	sf::Vector2f soundboxPosition;

	sf::Text inputText;
	std::string userInput = "";


	sf::Text mousePosText;
	bool showMousePos;

	//Initialize functions
	void initVariables();
	void initFont();
	void initGraphicsSettings();
	void initStateData();
	void initWindow();	
	void initStates();
	void initKeys();

	void resetPosition();

	void save_to_file();
	void load_from_file();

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
