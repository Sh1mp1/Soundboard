#pragma once
class Soundbox
{
private:

	//Initial plus
	sf::CircleShape circle;
	sf::RectangleShape vertical;
	sf::RectangleShape horizontal;

	sf::SoundBuffer soundBuffer;
	sf::Sound sound;

	sf::Sprite sprite;
	sf::Texture iconTexture;

	sf::RectangleShape box;
	sf::RectangleShape textbox;

	sf::Texture playButtonTexture;
	sf::Sprite playButton;

	sf::Texture stopButtonTexture;
	sf::Sprite stopButton;


	sf::Font font;

	std::string pathString;
	sf::Text pathText;

	bool initialized;	//Shows if the user has clicked the '+' icon to add this soundbox
	bool updateText;

	bool end;

	void initShape(const sf::Vector2f pos);
	void initVariables(const sf::Vector2f pos);
	void initFont();


	void updateSoundbox(const float& dt, const std::string user_input, const sf::Vector2i mouse_pos, const bool window_in_focus);

	void play();
public:

	Soundbox(const sf::Vector2f pos, const bool initialized);
	~Soundbox();

	const bool& getInitializedState() const;
	const bool& getEnd() const;
	const std::string getPathString() const;


	void initialize(const std::string path_string);
	void setPosition(const sf::Vector2f pos);

	void update(const float& dt, const std::string user_input, const sf::Vector2i mouse_pos, const bool window_in_focus);
	void render(sf::RenderTarget& target);
};

