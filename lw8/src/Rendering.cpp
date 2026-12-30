//
// Created by Вадим Патрушев on 27.12.2026.
//

#include "Application.h"
#include <iomanip>
#include <sstream>

constexpr auto TITLE_Y = 18;
constexpr auto STATUS_Y = 60;
constexpr auto TIME_Y = 86;
constexpr auto TOTAL_Y = 115;
constexpr auto PLANTS_Y = 140;
constexpr auto HERBIVORES_Y = 165;
constexpr auto PREDATORS_Y = 190;
constexpr auto PHOTOSYNTHESIS_Y = 218;
constexpr auto MOVING_Y = 243;
constexpr auto MUTANTS_Y = 268;
constexpr auto POPULATION_Y = 302;
constexpr auto CONTROLS_Y = 448;
constexpr auto GRID_Y = 568;
constexpr auto SIGHT_Y = 592;
constexpr auto REACH_Y = 616;
constexpr auto DANGER_Y = 640;
constexpr auto FIRST_PRESET_Y = 344;
constexpr auto PRESET_ROW_HEIGHT = 32;
constexpr auto HINT_FONT_SIZE = 15;
constexpr auto TITLE_FONT_SIZE = 22;
constexpr auto SECTION_FONT_SIZE = 19;
constexpr auto LABEL_X = 1010;
constexpr auto PRESET_ICON_X = 1246;
constexpr auto FOOTPRINT_ALPHA = 180;
constexpr auto RADIUS_SEGMENTS = 64;
constexpr auto SHADOW_RADIUS = 7;
constexpr auto SHADOW_SEGMENTS = 12;
constexpr auto POISON_MARK_SIZE = 14;
constexpr auto ENERGY_BAR_INNER_WIDTH = 12;
constexpr float PANEL_X = 992;

void Application::DrawBox(sf::Vector2f p, sf::Vector2f size, sf::Color color)
{
	sf::RectangleShape box(size);
	box.setPosition(p);
	box.setFillColor(color);
	m_window.draw(box);
}

void Application::DrawSprite(int index, sf::Vector2f center, bool left, SpriteRow row)
{
	sf::Sprite sprite(m_atlas, { { index * SPRITE_SIZE, static_cast<int>(row) * SPRITE_SIZE }, { SPRITE_SIZE, SPRITE_SIZE } });
	sprite.setOrigin({ SPRITE_SIZE / 2.f, SPRITE_SIZE / 2.f });
	sprite.setPosition(center);
	if (left)
	{
		sprite.setScale({ -1, 1 });
	}
	m_window.draw(sprite);
}

void Application::DrawOrganism(const Registry& registry, Entity entity, Position p, const Energy& energy, int index)
{
	auto center = ORIGIN + sf::Vector2f(std::round(float(p.x) * SCALE), std::round(float(p.y) * SCALE));
	sf::CircleShape shadow(SHADOW_RADIUS, SHADOW_SEGMENTS);
	shadow.setScale({ 1, .4f });
	shadow.setPosition(center + sf::Vector2f(-7, 4));
	shadow.setFillColor({ 26, 49, 32, 90 });
	m_window.draw(shadow);
	const auto* orientation = registry.FindComponent<Orientation>(entity);
	bool left = orientation && orientation->facingLeft;
	const bool poisoned = registry.HasComponent<Poisoning>(entity);
	auto row = registry.HasComponent<Mutated>(entity) ? SpriteRow::Mutated : SpriteRow::Normal;
	DrawSprite(index, center, left, poisoned ? SpriteRow::Poisoned : row);
	if (poisoned)
	{
		sf::Text mark(m_font, "!", POISON_MARK_SIZE);
		mark.setFillColor({ 99, 255, 86 });
		mark.setOutlineColor({ 16, 48, 28 });
		mark.setOutlineThickness(1.5f);
		mark.setPosition(center + sf::Vector2f(8, -18));
		m_window.draw(mark);
	}
	auto bar = center - sf::Vector2f(7, 12);
	DrawBox(bar, { 14, 3 }, { 34, 53, 39 });
	DrawBox(bar + sf::Vector2f(1, 1), { float(std::round(ENERGY_BAR_INNER_WIDTH * energy.current / energy.maximum)), 1 }, COLORS[index]);
}

void Application::Label(float y, const sf::String& value, sf::Color color, unsigned size)
{
	sf::Text text(m_font, value, size);
	text.setPosition({ LABEL_X, y });
	text.setFillColor(color);
	m_window.draw(text);
}

void Application::DrawTrails(const Registry& registry)
{
	registry.Each<Trail>([&](Entity, const Trail& trail) {
		for (const auto& print : trail.prints)
		{
			if (print.time <= 0)
			{
				continue;
			}
			sf::Sprite paw(m_atlas, { { 0, 2 * SPRITE_SIZE }, { 6, 6 } });
			paw.setOrigin({ 3, 3 });
			paw.setPosition(ORIGIN + sf::Vector2f(print.position.x, print.position.y) * SCALE);
			paw.setRotation(sf::radians(float(print.angle)));
			paw.setColor({ 255, 255, 255, static_cast<std::uint8_t>(FOOTPRINT_ALPHA * print.time / Trail::lifetime) });
			m_window.draw(paw);
		}
	});
}

void Application::SetFieldView()
{
	const sf::Vector2f field{ WIDTH * SCALE, HEIGHT * SCALE };
	const sf::Vector2f window(m_window.getDefaultView().getSize());
	auto origin = m_camera.Origin();
	sf::View view(sf::FloatRect(ORIGIN + sf::Vector2f(origin.x, origin.y) * SCALE, field / float(m_camera.Zoom())));
	view.setViewport({ ORIGIN.componentWiseDiv(window), field.componentWiseDiv(window) });
	m_window.setView(view);
}

void Application::DrawDebug(const Registry& registry)
{
	const float line = 1.f / float(m_camera.Zoom());
	if (m_debug.grid)
	{
		const sf::Color color{ 240, 255, 247, 140 };
		for (int x = 0; x <= Grid::COLUMNS; ++x)
		{
			DrawBox(ORIGIN + sf::Vector2f(x * Grid::CELL_SIZE * SCALE, 0), { line, HEIGHT * SCALE }, color);
		}
		for (int y = 0; y <= Grid::ROWS; ++y)
		{
			DrawBox(ORIGIN + sf::Vector2f(0, y * Grid::CELL_SIZE * SCALE), { WIDTH * SCALE, line }, color);
		}
	}
	auto circle = [&](Position p, double radius, sf::Color color) {
		const float r = float(radius) * SCALE;
		sf::CircleShape shape(r, RADIUS_SEGMENTS);
		shape.setOrigin({ r, r });
		shape.setPosition(ORIGIN + sf::Vector2f(p.x, p.y) * SCALE);
		shape.setFillColor(sf::Color::Transparent);
		shape.setOutlineColor(color);
		shape.setOutlineThickness(line * 1.5f);
		m_window.draw(shape);
	};
	m_debug.VisitRadii(registry, [&](Position p, double radius, DebugLayers::Radius type) {
		switch (type)
		{
		case DebugLayers::Radius::RadiusEat:
			circle(p, radius, { 100, 220, 255, 180 });
			break;
		case DebugLayers::Radius::Reach:
			circle(p, radius, { 255, 225, 85 });
			break;
		case DebugLayers::Radius::Danger:
			circle(p, radius, RED);
			break;
		}
	});
}

void Application::DrawField()
{
	SetFieldView();
	sf::Sprite meadow(m_meadow);
	meadow.setPosition(ORIGIN);
	m_window.draw(meadow);
	const auto& registry = m_world.GetRegistry();
	DrawTrails(registry);
	registry.Each<Position, Energy, FoodSource>([&](Entity entity, Position position, const Energy& energy, const FoodSource& food) {
		const auto* diet = registry.FindComponent<Diet>(entity);
		int index = food.kind == Food::Plant ? 0 : (diet && diet->kind == Food::Animal ? 2 : 1);
		DrawOrganism(registry, entity, position, energy, index);
	});
	DrawDebug(registry);
	m_window.setView(m_window.getDefaultView());
}

void Application::DrawStatistics()
{
	const auto stats = m_world.GetPopulationStats();
	Label(TITLE_Y, U"Искусственная жизнь", WHITE, TITLE_FONT_SIZE);
	std::ostringstream status;
	status << std::fixed << std::setprecision(2) << m_world.GetTime() << " s    " << m_clock.speed << "x";
	Label(STATUS_Y, m_clock.paused ? U"Пауза" : U"Симуляция", GREEN);
	Label(TIME_Y, status.str());
	Label(TOTAL_Y, sf::String(U"Всего живых     ") + std::to_string(stats.total));
	Label(PLANTS_Y, sf::String(U"Кусты     ") + std::to_string(stats.plants), GREEN);
	Label(HERBIVORES_Y, sf::String(U"Овцы     ") + std::to_string(stats.herbivores), CREAM);
	Label(PREDATORS_Y, sf::String(U"Волки     ") + std::to_string(stats.predators), RED);
	Label(PHOTOSYNTHESIS_Y, sf::String(U"С фотосинтезом     ") + std::to_string(stats.photosynthetic));
	Label(MOVING_Y, sf::String(U"Подвижные     ") + std::to_string(stats.moving));
	Label(MUTANTS_Y, sf::String(U"Мутанты     ") + std::to_string(stats.mutants), { 227, 175, 255 });
}

void Application::DrawPresetSelector()
{
	Label(POPULATION_Y, U"Начальная численность", WHITE, SECTION_FONT_SIZE);
	const std::array names{ U"1   Куст", U"2   Овца", U"3   Волк" };
	for (int i = 0; i < static_cast<int>(PRESETS.size()); ++i)
	{
		float y = FIRST_PRESET_Y + i * PRESET_ROW_HEIGHT;
		if (i == m_selected)
		{
			DrawBox({ 1002, y - 3 }, { 265, 28 }, { 54, 80, 65 });
		}
		DrawSprite(i, { PRESET_ICON_X, y + 10 });
		Label(y, sf::String(names[i]) + "     " + std::to_string(m_counts[i]), COLORS[i]);
	}
}

void Application::DrawControlHints()
{
	Label(CONTROLS_Y, U"1–3   Шаблон     Клик   Добавить\n↑ ↓   Численность     R   Заново\nПробел   Пауза    N   Шаг\n← →   Скорость\nКолесо   Масштаб    0   Сброс\nW A S D   Перемещение", WHITE, HINT_FONT_SIZE);
	Label(GRID_Y, U"G    Сетка", m_debug.grid ? GREEN : WHITE, HINT_FONT_SIZE);
	Label(SIGHT_Y, U"F    Поиск пищи", m_debug.radiusEat ? sf::Color(100, 220, 255) : WHITE, HINT_FONT_SIZE);
	Label(REACH_Y, U"E    Питание", m_debug.reach ? sf::Color(255, 225, 85) : WHITE, HINT_FONT_SIZE);
	Label(DANGER_Y, U"T    Опасность", m_debug.danger ? RED : WHITE, HINT_FONT_SIZE);
}

void Application::RenderSystem()
{
	m_window.clear({ 21, 40, 34 });
	DrawBox({ PANEL_X, 0 }, { WINDOW_SIZE.x - PANEL_X, WINDOW_SIZE.y }, { 30, 52, 45 });
	DrawField();
	DrawStatistics();
	DrawPresetSelector();
	DrawControlHints();
	m_window.display();
}
