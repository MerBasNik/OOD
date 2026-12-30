//
// Created by Вадим Патрушев on 27.12.2026.
//

#include "Application.h"
#include <iomanip>
#include <sstream>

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
	sf::CircleShape shadow(7, 12);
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
		sf::Text mark(m_font, "!", 14);
		mark.setFillColor({ 99, 255, 86 });
		mark.setOutlineColor({ 16, 48, 28 });
		mark.setOutlineThickness(1.5f);
		mark.setPosition(center + sf::Vector2f(8, -18));
		m_window.draw(mark);
	}
	auto bar = center - sf::Vector2f(7, 12);
	DrawBox(bar, { 14, 3 }, { 34, 53, 39 });
	DrawBox(bar + sf::Vector2f(1, 1), { float(std::round(12 * energy.current / energy.maximum)), 1 }, COLORS[index]);
}

void Application::Label(float y, const sf::String& value, sf::Color color, unsigned size)
{
	sf::Text text(m_font, value, size);
	text.setPosition({ 1010, y });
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
			paw.setColor({ 255, 255, 255, static_cast<std::uint8_t>(180 * print.time / Trail::lifetime) });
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
		sf::CircleShape shape(r, 64);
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
		case DebugLayers::Radius::Sight:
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

void Application::RenderSystem()
{
	m_window.clear({ 21, 40, 34 });
	DrawBox({ 992, 0 }, { 288, 680 }, { 30, 52, 45 });
	SetFieldView();
	sf::Sprite meadow(m_meadow);
	meadow.setPosition(ORIGIN);
	m_window.draw(meadow);
	const auto& registry = m_world.GetRegistry();
	DrawTrails(registry);
	const auto stats = m_world.GetPopulationStats();
	registry.Each<Position, Energy, FoodSource>([&](Entity entity, Position position, const Energy& energy, const FoodSource& food) {
		const auto* diet = registry.FindComponent<Diet>(entity);
		int index = food.kind == Food::Plant ? 0 : (diet && diet->kind == Food::Animal ? 2 : 1);
		DrawOrganism(registry, entity, position, energy, index);
	});
	DrawDebug(registry);
	m_window.setView(m_window.getDefaultView());
	Label(18, U"Искусственная жизнь", WHITE, 22);
	std::ostringstream status;
	status << std::fixed << std::setprecision(2) << m_world.GetTime() << " s    " << m_clock.speed << "x";
	Label(60, m_clock.paused ? U"Пауза" : U"Симуляция", GREEN);
	Label(86, status.str());
	Label(115, sf::String(U"Всего живых     ") + std::to_string(stats.total));
	Label(140, sf::String(U"Кусты     ") + std::to_string(stats.plants), GREEN);
	Label(165, sf::String(U"Овцы     ") + std::to_string(stats.herbivores), CREAM);
	Label(190, sf::String(U"Волки     ") + std::to_string(stats.predators), RED);
	Label(218, sf::String(U"С фотосинтезом     ") + std::to_string(stats.photosynthetic));
	Label(243, sf::String(U"Подвижные     ") + std::to_string(stats.moving));
	Label(268, sf::String(U"Мутанты     ") + std::to_string(stats.mutants), { 227, 175, 255 });
	Label(302, U"Начальная численность", WHITE, 19);
	const std::array names{ U"1   Куст", U"2   Овца", U"3   Волк" };
	for (int i = 0; i < 3; ++i)
	{
		float y = 344 + i * 32;
		if (i == m_selected)
		{
			DrawBox({ 1002, y - 3 }, { 265, 28 }, { 54, 80, 65 });
		}
		DrawSprite(i, { 1246, y + 10 });
		Label(y, sf::String(names[i]) + "     " + std::to_string(m_counts[i]), COLORS[i]);
	}
	Label(448, U"1–3   Шаблон     Клик   Добавить\n↑ ↓   Численность     R   Заново\nПробел   Пауза    N   Шаг\n← →   Скорость\nКолесо   Масштаб    0   Сброс\nW A S D   Перемещение", WHITE, 15);
	Label(568, U"G    Сетка", m_debug.grid ? GREEN : WHITE, 15);
	Label(592, U"F    Поиск пищи", m_debug.sight ? sf::Color(100, 220, 255) : WHITE, 15);
	Label(616, U"E    Питание", m_debug.reach ? sf::Color(255, 225, 85) : WHITE, 15);
	Label(640, U"T    Опасность", m_debug.danger ? RED : WHITE, 15);
	m_window.display();
}
