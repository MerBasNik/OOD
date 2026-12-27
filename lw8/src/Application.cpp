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
		double seconds = clock.restart().asSeconds();
		m_clock.Advance(m_world, seconds);
		while (auto event = m_window.pollEvent())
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
			if (auto click = event->getIf<sf::Event::MouseButtonPressed>(); click && click->button == sf::Mouse::Button::Left)
			{
				auto p = (m_window.mapPixelToCoords(click->position) - ORIGIN) / SCALE;
				if (p.x >= 0 && p.x <= WIDTH && p.y >= 0 && p.y <= HEIGHT)
				{
					m_world.CreateOrganism(PRESETS[m_selected], { p.x, p.y });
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
	switch (key)
	{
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
