#include "stdafx.h"
#include "Game.h"



float mouseWheelDelta;

//Initialization functions
void Game::initVariables()
{
	this->window = nullptr;
	this->dt = 0.f;

	this->gridSize = 64.f;



	
	this->inputText.setFont(font);
	this->inputText.setCharacterSize(24);
	this->inputText.setFillColor(sf::Color::Black);
	this->inputText.setPosition(110, 80);

	this->sounds.push_back(new Soundbox(sf::Vector2f(100.f, 100.f)));
}

void Game::initFont()
{
	if (!this->font.loadFromFile("Font/Roboto-Black.ttf"))
	{
		std::cout << "ERROR::GAME::COULDNT LOAD FONT" << '\n';
	}
	
}

void Game::initGraphicsSettings()
{
}

void Game::initStateData()
{
	//this->stateData.window = this->window;
	//this->stateData.gfxSettings = &this->gfxSettings;
	//this->stateData.supportedKeys = &this->supportedKeys;
	//this->stateData.states = &this->states;
	//this->stateData.gridSize = this->gridSize;
	//this->stateData.font = &this->font;
	//this->stateData.mouseWheelDelta = &this->mouseWheelDelta;
	//this->stateData.event = &this->event;
}

void Game::initWindow()
{
	//if (this->gfxSettings.fullScreen)
	//	this->window = new sf::RenderWindow(this->gfxSettings.resolution, this->gfxSettings.title, sf::Style::Fullscreen, this->gfxSettings.contextSettings);
	//
	//else
	//	this->window = new sf::RenderWindow(this->gfxSettings.resolution, this->gfxSettings.title, sf::Style::Titlebar | sf::Style::Close, this->gfxSettings.contextSettings);

	this->window = new sf::RenderWindow(sf::VideoMode(1280, 720), "Soundboard");

	this->window->setFramerateLimit(24);
	this->window->setVerticalSyncEnabled(false);	
}



void Game::initStates()
{
	//this->states.push(new MainMenuState(&this->stateData));
}

void Game::initKeys()
{

	//std::ifstream ifs("config/supported_keys.ini");
	//
	//if (ifs.is_open())
	//{
	//	std::string key;
	//	int key_value;
	//	while (ifs >> key >> key_value)
	//	{
	//		this->supportedKeys.emplace(key, key_value);
	//	}
	//
	//}
	//ifs.close();
}	//


//Constructor & Destructor
Game::Game()
{
	this->initVariables();
	this->initFont();
	this->initGraphicsSettings();
	this->initWindow();
	this->initKeys();
	this->initStateData();
	this->initStates();	
}


Game::~Game()
{
	//delete this->window;
	//
	//while (!this->states.empty())
	//{
	//	delete this->states.top();
	//
	//	this->states.pop();
	//}

	delete this->window;

	for (auto& i : this->sounds)
	{
		delete i;
	}
	this->sounds.clear();
}


void Game::run()
{
	while (this->window->isOpen())
	{
		this->updateDt();

		this->update();
		this->render();
	}
}

void Game::endGame()
{
	//Ending app
}

//Functions

void Game::updateDt()
{
	//Updates dt to the time it takes to render 1 frame

	this->dt = this->dtClock.restart().asSeconds();
}

void Game::pollEvents()
{
	this->userInput = "";
	this->mouseWheelDelta = 0.f;
	while (this->window->pollEvent(this->event))
	{
		switch (this->event.type)
		{
		case sf::Event::Closed:
			this->window->close();
			break;

		case sf::Event::MouseWheelScrolled: 
			this->mouseWheelDelta = this->event.mouseWheelScroll.delta;
			break;

		case sf::Event::TextEntered:
		
			if (event.text.unicode == 8)  
			{
				this->userInput = "back";
			}
			else if (event.text.unicode < 128)  
			{
				this->userInput += static_cast<char>(event.text.unicode);
			}

		
		}
	}
}

void Game::update()
{
	this->pollEvents();

	for (auto& item : this->sounds)
	{
		item->update(this->dt, this->userInput, sf::Mouse::getPosition(*this->window), this->window->hasFocus());
	}
}

void Game::render()
{
	//this->window->clear(sf::Color(129, 235, 255));
	this->window->clear();

	//if (!this->states.empty())
	//{
	//	this->states.top()->render();
	//}

	for (auto& item : this->sounds)
	{
		item->render(*this->window);
	}

	this->window->display();
}
