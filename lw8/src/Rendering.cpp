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

void Application::DrawOrganism(const Registry& registry, Entity entity, int index)
{
	auto p = registry.GetComponent<Position>(entity);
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
	const auto& energy = registry.GetComponent<Energy>(entity);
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
			if (print.remaining <= 0)
			{
				continue;
			}
			sf::Sprite paw(m_atlas, { { 0, 2 * SPRITE_SIZE }, { 6, 6 } });
			paw.setOrigin({ 3, 3 });
			paw.setPosition(ORIGIN + sf::Vector2f(print.position.x, print.position.y) * SCALE);
			paw.setRotation(sf::radians(float(print.angle)));
			paw.setColor({ 255, 255, 255, static_cast<std::uint8_t>(180 * print.remaining / Trail::lifetime) });
			m_window.draw(paw);
		}
	});
}

void Application::RenderSystem()
{
	m_window.clear({ 21, 40, 34 });
	DrawBox({ 992, 0 }, { 288, 680 }, { 30, 52, 45 });
	sf::Sprite meadow(m_meadow);
	meadow.setPosition(ORIGIN);
	m_window.draw(meadow);
	const auto& registry = m_world.GetRegistry();
	DrawTrails(registry);
	const auto stats = m_world.GetPopulationStats();
	registry.Each<Position, Energy, FoodSource>([&](Entity entity, const Position&, const Energy&, const FoodSource& food) {
		const auto* diet = registry.FindComponent<Diet>(entity);
		int index = food.kind == Food::Plant ? 0 : (diet && diet->kind == Food::Animal ? 2 : 1);
		DrawOrganism(registry, entity, index);
	});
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
	Label(458, U"1–3     Выбрать шаблон\nКлик   Добавить на поле\n↑ ↓       Изменить число\nR         Перезапустить\n\nПробел    Старт / пауза\nN             Один шаг\n← →        Скорость");
	m_window.display();
}
