#ifndef OOD_LIFE_APPLICATION_H
#define OOD_LIFE_APPLICATION_H

#include "SimulationClock.h"
#include <SFML/Graphics.hpp>
#include <array>

class Application
{
public:
	void Run();

private:
	inline static constexpr float SCALE = 4;
	inline static constexpr sf::Vector2f ORIGIN{ 16, 20 };
	inline static constexpr sf::Color GREEN{ 106, 222, 144 }, BLUE{ 100, 179, 255 }, RED{ 255, 113, 99 }, WHITE{ 228, 238, 245 };
	inline static constexpr std::array COLORS{ GREEN, BLUE, RED };
	inline static constexpr std::array PRESETS{ Preset::Plant, Preset::Herbivore, Preset::Predator };

	void Restart();
	void HandleKey(sf::Keyboard::Key key);
	void Draw();
	void Label(float y, const sf::String& value, sf::Color color = WHITE, unsigned size = 16);
	void DrawBox(sf::Vector2f p, sf::Vector2f size, sf::Color color);
	void DrawOrganism(const Organisms& organisms, Entity id, sf::Color color);

	sf::RenderWindow m_window{ sf::VideoMode({ 1280, 680 }), "Artificial Life", sf::Style::Titlebar | sf::Style::Close };
	sf::Font m_font{ "/System/Library/Fonts/Helvetica.ttc" };
	World m_world;
	SimulationClock m_clock;
	std::array<int, 3> m_counts{ 160, 35, 6 };
	int m_selected = 0;
};
#endif
