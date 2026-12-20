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

void Application::DrawOrganism(const Organisms& organisms, Entity id, sf::Color color)
{
	auto p = organisms.Get<Position>(id);
	auto center = ORIGIN + sf::Vector2f(float(p.x), float(p.y)) * SCALE;
	if (organisms.Has<Movement>(id))
	{
		DrawBox(center - sf::Vector2f(10, 1), { 7, 2 }, WHITE);
	}
	bool plant = organisms.Get<FoodSource>(id).kind == Food::Plant;
	sf::CircleShape shape(7, plant ? 3 : 4);
	shape.setOrigin({ 7, 7 });
	shape.setPosition(center);
	if (!plant)
	{
		shape.setRotation(sf::degrees(45));
	}
	shape.setFillColor(color);
	m_window.draw(shape);
	auto energy = organisms.Get<Energy>(id);
	auto bar = center - sf::Vector2f(7, 11);
	DrawBox(bar, { 14, 2 }, { 70, 85, 96 });
	DrawBox(bar, { float(14 * energy.current / energy.maximum), 2 }, WHITE);
}

void Application::Label(float y, const sf::String& value, sf::Color color, unsigned size)
{
	sf::Text text(m_font, value, size);
	text.setPosition({ 1010, y });
	text.setFillColor(color);
	m_window.draw(text);
}

void Application::Draw()
{
	m_window.clear({ 15, 25, 34 });
	DrawBox({ 992, 0 }, { 288, 680 }, { 28, 42, 55 });
	const auto& organisms = m_world.GetOrganisms();
	std::array<int, 3> counts{};
	int moving = 0;
	auto ids = organisms.Select<Position, Energy, FoodSource>();
	for (auto id : ids)
	{
		bool photo = organisms.Has<Photosynthesis>(id);
		counts[0] += photo;
		moving += organisms.Has<Movement>(id);
		auto color = photo ? GREEN : WHITE;
		if (organisms.Has<Diet>(id))
		{
			int index = organisms.Get<Diet>(id).kind == Food::Plant ? 1 : 2;
			++counts[index];
			color = COLORS[index];
		}
		DrawOrganism(organisms, id, color);
	}
	Label(18, U"Искусственная жизнь", WHITE, 22);
	std::ostringstream status;
	status << std::fixed << std::setprecision(2) << m_world.GetTime() << " s    " << m_clock.speed << "x";
	Label(60, m_clock.paused ? U"Пауза" : U"Симуляция", GREEN);
	Label(86, status.str());
	Label(130, sf::String(U"Всего живых     ") + std::to_string(ids.size()));
	Label(158, sf::String(U"Фотосинтез     ") + std::to_string(counts[0]), GREEN);
	Label(186, sf::String(U"Травоядные     ") + std::to_string(counts[1]), BLUE);
	Label(214, sf::String(U"Хищники     ") + std::to_string(counts[2]), RED);
	Label(242, sf::String(U"Подвижные     ") + std::to_string(moving));
	Label(302, U"Начальная численность", WHITE, 19);
	const std::array names{ U"1   Растение", U"2   Травоядное", U"3   Хищник" };
	for (int i = 0; i < 3; ++i)
	{
		float y = 344 + i * 32;
		if (i == m_selected)
		{
			DrawBox({ 1002, y - 3 }, { 265, 28 }, { 51, 70, 89 });
		}
		Label(y, sf::String(names[i]) + "     " + std::to_string(m_counts[i]), COLORS[i]);
	}
	Label(458, U"1–3     Выбрать шаблон\nКлик   Добавить на поле\n↑ ↓       Изменить число\nR         Перезапустить\n\nПробел    Старт / пауза\nN             Один шаг\n← →        Скорость");
	m_window.display();
}
