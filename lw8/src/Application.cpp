//
// Created by Вадим Патрушев on 27.12.2026.
//

#include "Application.h"
#include <random>

void Application::Run()
{
	m_window.setFramerateLimit(60);
	Restart();
	sf::Clock clock;
	while (m_window.isOpen())
	{
		const double seconds = clock.restart().asSeconds();
		m_clock.Advance(m_world, seconds);
		while (const auto event = m_window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
			{
				m_window.close();
				return;
			}
			if (auto key = event->getIf<sf::Event::KeyPressed>())
			{
				HandleKey(key->code);
			}
			auto cursor = [&](sf::Vector2i pixel) {
				auto p = (m_window.mapPixelToCoords(pixel, m_window.getDefaultView()) - ORIGIN) / SCALE;
				return Position{ p.x, p.y };
			};
			if (auto wheel = event->getIf<sf::Event::MouseWheelScrolled>())
			{
				auto p = cursor(wheel->position);
				if (Clamp(p) == p)
				{
					m_camera.ZoomAt(p, std::pow(1.25, wheel->delta));
				}
			}
			if (auto click = event->getIf<sf::Event::MouseButtonPressed>(); click && click->button == sf::Mouse::Button::Left)
			{
				auto p = cursor(click->position);
				if (Clamp(p) == p)
				{
					m_world.CreateOrganism(PRESETS[m_selected], m_camera.WorldPoint(p));
				}
			}
		}
		RenderSystem();
	}
}

void Application::Restart()
{
	m_world = World(std::random_device{}());
	m_world.Populate(m_counts[0], m_counts[1], m_counts[2]);
	m_clock = {};
}

void Application::HandleKey(sf::Keyboard::Key key)
{
	using Key = sf::Keyboard::Key;
	const double step = 16 / m_camera.Zoom();
	switch (key)
	{
	case Key::W:
		m_camera.Pan({ 0, -step });
		break;
	case Key::S:
		m_camera.Pan({ 0, step });
		break;
	case Key::A:
		m_camera.Pan({ -step, 0 });
		break;
	case Key::D:
		m_camera.Pan({ step, 0 });
		break;
	case Key::Num0:
		m_camera = {};
		break;
	case Key::G:
		m_debug.grid = !m_debug.grid;
		break;
	case Key::F:
		m_debug.sight = !m_debug.sight;
		break;
	case Key::E:
		m_debug.reach = !m_debug.reach;
		break;
	case Key::T:
		m_debug.danger = !m_debug.danger;
		break;
	case Key::Space:
		m_clock.paused = !m_clock.paused;
		break;
	case Key::N:
		if (m_clock.paused)
		{
			m_world.Update();
		}
		break;
	case Key::R:
		Restart();
		break;
	case Key::Left:
		m_clock.speed = std::max(0.25, m_clock.speed / 2);
		break;
	case Key::Right:
		m_clock.speed = std::min(4., m_clock.speed * 2);
		break;
	case Key::Num1:
		m_selected = 0;
		break;
	case Key::Num2:
		m_selected = 1;
		break;
	case Key::Num3:
		m_selected = 2;
		break;
	case Key::Up:
		++m_counts[m_selected];
		break;
	case Key::Down:
		m_counts[m_selected] = std::max(0, m_counts[m_selected] - 1);
		break;
	default:
		break;
	}
}
