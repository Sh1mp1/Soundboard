#include "stdafx.h"
#include "Soundbox.h"





Soundbox::Soundbox(const sf::Vector2f pos)
{
	this->initFont();
	this->initVariables(pos);
}

Soundbox::~Soundbox()
{
}

void Soundbox::initFont()
{
	if (!this->font.loadFromFile("Font/Roboto-Black.ttf"))
	{
		std::cout << "ERROR::SOUNDBOX::COULDNT LOAD FONT\n";
	}

	this->pathText.setFont(this->font);
}
void Soundbox::play()
{
	std::string path = "Sounds/" + this->pathText.getString() + ".mp3";
	if (!this->soundBuffer.loadFromFile(path))
	{
		std::cout << "ERROR::SOUNDBOX::COULDNT LOAD SOUNDBUFFER\n";
		return;
	}

	this->sound.setBuffer(this->soundBuffer);
	this->sound.play();
}
void Soundbox::initVariables(const sf::Vector2f pos)
{
	this->soundInitialized = false;
	this->updateText = false;
	

	this->box.setPosition(pos);
	this->box.setSize(sf::Vector2f(200.f, 270.f));
	this->box.setFillColor(sf::Color(200, 200, 200, 75));

	this->textbox.setSize(sf::Vector2f(this->box.getSize().x, 50.f));
	this->textbox.setPosition(sf::Vector2f(pos.x, pos.y + 125.f));
	this->textbox.setFillColor(sf::Color(210, 210, 210, 100));

	this->pathString = "";
	this->pathText.setString("Insert File Path");
	this->pathText.setPosition(this->textbox.getPosition());


	if (!this->iconTexture.loadFromFile("Textures/Note.png"))
	{
		std::cout << "ERROR::SOUNDBOX::COULDNT LOAD TEXTURE";
	}
	this->sprite.setTexture(this->iconTexture);
	this->sprite.setScale(sf::Vector2f(0.1f, 0.1f));
	this->sprite.setPosition(pos.x + (this->box.getGlobalBounds().width / 2) - (this->sprite.getGlobalBounds().width / 2),
							 pos.y);



	if (!this->playButtonTexture.loadFromFile("Textures/Play.png"))
	{
		std::cout << "ERROR::SOUNDBOX::COULDNT LOAD TEXTURE";
	}
	this->playButton.setTexture(this->playButtonTexture);
	this->playButton.setScale(sf::Vector2f(0.25f, 0.25f));
	this->playButton.setPosition(pos.x + (this->box.getGlobalBounds().width / 2) - (this->playButton.getGlobalBounds().width / 2),
								 pos.y + 160);
}

void Soundbox::update(const float& dt, const std::string user_input, const sf::Vector2i mouse_pos, const bool window_in_focus)
{
	if (!this->updateText && this->pathText.getString().isEmpty())
	{
		this->pathText.setString("Insert File Path");
	}




	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter))
	{
		this->updateText = false;

		this->pathText.setPosition(sf::Vector2f(this->textbox.getPosition().x + (this->textbox.getSize().x / 2) - (this->pathText.getGlobalBounds().width / 2),
												this->pathText.getPosition().y));
	}

	if (sf::Mouse::isButtonPressed(sf::Mouse::Left) && this->textbox.getGlobalBounds().contains(sf::Vector2f(mouse_pos.x, mouse_pos.y)))
	{
		this->updateText = true;
		this->pathText.setString("");
	}

	if (sf::Mouse::isButtonPressed(sf::Mouse::Left) && this->playButton.getGlobalBounds().contains(sf::Vector2f(mouse_pos.x, mouse_pos.y)) && window_in_focus)
	{
		this->play();
	}

	if (this->updateText)
	{
		if (user_input == "back")
		{
			
			if (!this->pathString.empty())
			{

				this->pathString.pop_back();
			}
			return;
			
		}
		this->pathString += user_input;
		this->pathText.setString(this->pathString);
	}
}
void Soundbox::render(sf::RenderTarget& target)
{
	target.draw(this->box);
	target.draw(this->sprite);
	target.draw(this->textbox);
	target.draw(this->pathText);
	target.draw(this->playButton);
}
