#include "stdafx.h"
#include "Soundbox.h"





Soundbox::Soundbox(const sf::Vector2f pos, const bool initialized)
{
	this->initialized = initialized;
	this->end = false;

	this->initFont();
	this->initShape(pos);
	this->initVariables(pos);
}

Soundbox::~Soundbox()
{
}

const bool& Soundbox::getInitializedState() const
{
	return this->initialized;
}

const bool& Soundbox::getEnd() const
{
	return this->end;
}

const std::string Soundbox::getPathString() const
{
	return this->pathString;
}

void Soundbox::initialize(const std::string path_string)
{
	this->initialized = true;
	this->pathString = path_string;
	this->pathText.setString(path_string);
}

void Soundbox::setPosition(const sf::Vector2f pos)
{
	this->box.setPosition(pos);

	this->box.setPosition(pos);
	this->textbox.setPosition(sf::Vector2f(pos.x, pos.y + 125.f));
	this->pathText.setPosition(this->textbox.getPosition());
	this->sprite.setPosition(pos.x + (this->box.getGlobalBounds().width / 2) - (this->sprite.getGlobalBounds().width / 2),
		pos.y);
	this->playButton.setPosition(pos.x,
		pos.y + 175.f);
	this->stopButton.setPosition(pos.x + this->playButton.getGlobalBounds().width + 10.f, this->playButton.getPosition().y);
	this->circle.setPosition(pos);
	this->horizontal.setPosition(pos + sf::Vector2f(this->circle.getRadius(), this->circle.getRadius()));
	this->vertical.setPosition(pos + sf::Vector2f(100.f, 100.f));

}

void Soundbox::initFont()
{
	if (!this->font.loadFromFile("Font/Roboto-Black.ttf"))
	{
		std::cout << "ERROR::SOUNDBOX::COULDNT LOAD FONT\n";
	}

	this->pathText.setFont(this->font);
}
void Soundbox::updateSoundbox(const float& dt, const std::string user_input, const sf::Vector2i mouse_pos, const bool window_in_focus)
{


	if (this->box.getGlobalBounds().contains(sf::Vector2f(mouse_pos.x, mouse_pos.y)))
	{
		this->box.setFillColor(sf::Color(200, 200, 200, 100));
	}
	else
	{
		this->box.setFillColor(sf::Color(200, 200, 200, 75));
	}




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

	if (sf::Mouse::isButtonPressed(sf::Mouse::Left) && this->stopButton.getGlobalBounds().contains(sf::Vector2f(mouse_pos.x, mouse_pos.y)) && window_in_focus)
	{
		if (this->sound.getStatus() == sf::SoundSource::Playing)
		{
			this->sound.stop(); 
		}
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


	//Remove button
	if (sf::Mouse::isButtonPressed(sf::Mouse::Right) && this->sprite.getGlobalBounds().contains(sf::Vector2f(mouse_pos.x, mouse_pos.y)))
	{
		this->end = true;
	}
}
void Soundbox::play()
{
	std::string path = "Sounds/" + this->pathText.getString() + ".mp3";
	if (!this->soundBuffer.loadFromFile(path))
	{
		path = "Sounds/" + this->pathText.getString() + ".wav";
		if (!this->soundBuffer.loadFromFile(path))
		{
			std::cout << "ERROR::SOUNDBOX::COULDNT LOAD SOUNDBUFFER\n";
			return;
		}		
	}

	this->sound.setBuffer(this->soundBuffer);
	this->sound.play();

	
}
void Soundbox::initShape(const sf::Vector2f pos)
{
	this->circle.setFillColor(sf::Color(200, 200, 200, 20));
	this->circle.setOutlineThickness(5.f);
	this->circle.setOutlineColor(sf::Color::White);
	this->circle.setPosition(pos);
	this->circle.setRadius(100.f);


	this->horizontal.setSize(sf::Vector2f(120.f, 10.f));
	this->horizontal.setFillColor(sf::Color::White);
	this->horizontal.setOrigin(120.f / 2.f, 10.f / 2.f);
	this->horizontal.setPosition(pos + sf::Vector2f(this->circle.getRadius(), this->circle.getRadius()));


	this->vertical.setSize(sf::Vector2f(10.f, 120.f));
	this->vertical.setFillColor(sf::Color::White);
	this->vertical.setOrigin(10.f / 2.f, 120.f / 2.f);
	this->vertical.setPosition(pos + sf::Vector2f(100.f, 100.f));
}
void Soundbox::initVariables(const sf::Vector2f pos)
{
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
	}

	//this->playButton.setScale(scaleX, scaleY);
	this->playButton.setTexture(this->playButtonTexture);
	this->playButton.setScale(sf::Vector2f(0.15f, 0.15f));
	//this->playButton.setSize(sf::Vector2f(200.f, 200.f));
	this->playButton.setPosition(pos.x,
								 pos.y + 175.f);

	if (!this->stopButtonTexture.loadFromFile("Textures/Stop.png"))
	{
		std::cout << "ERROR::SOUNDBOX::COULDNT LOAD TEXTURE";
	}
	this->stopButton.setTexture(this->stopButtonTexture);
	this->stopButton.setScale(sf::Vector2f(0.32f, 0.32f));
	this->stopButton.setPosition(pos.x + this->playButton.getGlobalBounds().width + 10.f, this->playButton.getPosition().y);

}

void Soundbox::update(const float& dt, const std::string user_input, const sf::Vector2i mouse_pos, const bool window_in_focus)
{
	if (this->initialized)
	{
		this->updateSoundbox(dt, user_input, mouse_pos, window_in_focus);
	}


	else
	{
		if (this->circle.getGlobalBounds().contains(sf::Vector2f(mouse_pos.x, mouse_pos.y)))
		{
			this->circle.setFillColor(sf::Color(200, 200, 200, 100));
			if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
			{
				this->initialized = true;

			}

		}
		else
		{
			this->circle.setFillColor(sf::Color(200, 200, 200, 20));
		}
	}
}
void Soundbox::render(sf::RenderTarget& target)
{

	if (this->initialized)
	{
		target.draw(this->box);
		target.draw(this->sprite);
		target.draw(this->textbox);
		target.draw(this->pathText);
		target.draw(this->playButton);
		target.draw(this->stopButton);

		//sf::RectangleShape box(sf::Vector2f(this->stopButton.getGlobalBounds().width, this->stopButton.getGlobalBounds().height));
		//box.setPosition(this->stopButton.getPosition());
		//box.setFillColor(sf::Color(100, 0, 0, 50));
		//target.draw(box);
	}
	
	else
	{
		target.draw(this->circle);
		target.draw(this->horizontal);
		target.draw(this->vertical);
	}
		
}
