#pragma once
class Soundbox
{
private:

	sf::SoundBuffer soundBuffer;
	sf::Sound sound;

	sf::Sprite sprite;
	sf::Texture iconTexture;

	sf::RectangleShape box;
	sf::RectangleShape textbox;

	sf::Texture playButtonTexture;
	sf::Sprite playButton;

	sf::Font font;

	std::string pathString;
	sf::Text pathText;

	bool soundInitialized;
	bool updateText;


	void initVariables(const sf::Vector2f pos);
	void initFont();

	void play();
public:

	Soundbox(const sf::Vector2f pos);
	~Soundbox();

	void update(const float& dt, const std::string user_input, const sf::Vector2i mouse_pos, const bool window_in_focus);
	void render(sf::RenderTarget& target);
};

