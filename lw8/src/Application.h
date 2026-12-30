//
// Created by Вадим Патрушев on 27.12.2026.
//

#ifndef OOD_LIFE_APPLICATION_H
#define OOD_LIFE_APPLICATION_H

#include "Camera.h"
#include "DebugLayers.h"
#include "Landscape.h"
#include "SimulationClock.h"
#include <SFML/Graphics.hpp>
#include <array>

class Application
{
public:
	void Run();

private:
	static constexpr sf::Vector2u WINDOW_SIZE{ 1280, 680 };
	static constexpr unsigned LABEL_SIZE = 16;
	static constexpr std::array DEFAULT_COUNTS{ 160, 40, 10 };
	static constexpr float SCALE = 4;
	static constexpr sf::Vector2f ORIGIN{ 16, 20 };
	static constexpr sf::Color GREEN{ 175, 219, 112 };
	static constexpr sf::Color CREAM{ 255, 240, 197 };
	static constexpr sf::Color RED{ 255, 113, 99 };
	static constexpr sf::Color WHITE{ 228, 238, 245 };
	static constexpr std::array COLORS{ GREEN, CREAM, RED };
	static constexpr std::array PRESETS{ Preset::Plant, Preset::Herbivore, Preset::Predator };

	void Restart();
	void HandleKey(sf::Keyboard::Key key);
	void RenderSystem();
	void DrawField();
	void DrawStatistics();
	void DrawPresetSelector();
	void DrawControlHints();
	bool ProcessEvents();
	Position FieldPoint(sf::Vector2i pixel) const;
	bool HandleCameraKey(sf::Keyboard::Key key);
	bool HandleDebugKey(sf::Keyboard::Key key);
	bool HandleSimulationKey(sf::Keyboard::Key key);
	bool HandlePresetKey(sf::Keyboard::Key key);

	void DrawDebug(const Registry& registry);
	void SetFieldView();
	void DrawTrails(const Registry& registry);
	void Label(float y, const sf::String& value, sf::Color color = WHITE, unsigned size = LABEL_SIZE);
	void DrawBox(sf::Vector2f p, sf::Vector2f size, sf::Color color);
	void DrawOrganism(const Registry& registry, Entity entity, Position p, const Energy& energy, int index);
	void DrawSprite(int index, sf::Vector2f center, bool left = false, SpriteRow row = SpriteRow::Normal);

	sf::RenderWindow m_window{ sf::VideoMode(WINDOW_SIZE), "Artificial Life", sf::Style::Titlebar | sf::Style::Close };
	sf::Texture m_meadow{ CreateMeadow({ static_cast<unsigned>(WIDTH * SCALE), static_cast<unsigned>(HEIGHT* SCALE) }) };
	sf::Texture m_atlas{ CreateOrganismAtlas() };
	sf::Font m_font{ "/System/Library/Fonts/Helvetica.ttc" };
	Camera m_camera;
	DebugLayers m_debug;
	World m_world;
	SimulationClock m_clock;
	std::array<int, PRESETS.size()> m_counts = DEFAULT_COUNTS;
	int m_selected = 0;
};
#endif
