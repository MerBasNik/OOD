//
// Created by Вадим Патрушев on 27.12.2026.
//

#include "Application.h"
#include <random>

constexpr auto FRAME_RATE_LIMIT = 60;
constexpr auto WHEEL_ZOOM_FACTOR = 1.25;
constexpr auto CAMERA_STEP = 16;
constexpr auto MIN_SIMULATION_SPEED = 0.25;
constexpr auto MAX_SIMULATION_SPEED = 4.;
constexpr auto SPEED_FACTOR = 2;

void Application::Run()
{
	m_window.setFramerateLimit(FRAME_RATE_LIMIT);
	Restart();
	sf::Clock clock;
	while (m_window.isOpen())
	{
		const double seconds = clock.restart().asSeconds();
		m_clock.Advance(m_world, seconds);
		if (!ProcessEvents())
		{
			return;
		}
		RenderSystem();
	}
}

Position Application::FieldPoint(const sf::Vector2i pixel) const
{
	auto p = (m_window.mapPixelToCoords(pixel, m_window.getDefaultView()) - ORIGIN) / SCALE;
	return { p.x, p.y };
}

bool Application::ProcessEvents()
{
	while (const auto event = m_window.pollEvent())
	{
		if (event->is<sf::Event::Closed>())
		{
			m_window.close();
			return false;
		}
		if (auto key = event->getIf<sf::Event::KeyPressed>())
		{
			HandleKey(key->code);
		}
		if (auto wheel = event->getIf<sf::Event::MouseWheelScrolled>())
		{
			auto p = FieldPoint(wheel->position);
			if (Clamp(p) == p)
			{
				m_camera.ZoomAt(p, std::pow(WHEEL_ZOOM_FACTOR, wheel->delta));
			}
		}
		if (auto click = event->getIf<sf::Event::MouseButtonPressed>(); click && click->button == sf::Mouse::Button::Left)
		{
			auto p = FieldPoint(click->position);
			if (Clamp(p) == p)
			{
				m_world.CreateOrganism(PRESETS[m_selected], m_camera.WorldPoint(p));
			}
		}
	}
	return true;
}

void Application::Restart()
{
	m_world = World(std::random_device{}());
	m_world.Populate(m_counts[0], m_counts[1], m_counts[2]);
	m_clock = {};
}

bool Application::HandleCameraKey(const sf::Keyboard::Key key)
{
	using Key = sf::Keyboard::Key;
	const double step = CAMERA_STEP / m_camera.Zoom();
	switch (key)
	{
	case Key::W:
		m_camera.Step({ 0, -step });
		return true;
	case Key::S:
		m_camera.Step({ 0, step });
		return true;
	case Key::A:
		m_camera.Step({ -step, 0 });
		return true;
	case Key::D:
		m_camera.Step({ step, 0 });
		return true;
	case Key::Num0:
		m_camera = {};
		return true;
	default:
		return false;
	}
}

bool Application::HandleDebugKey(const sf::Keyboard::Key key)
{
	using Key = sf::Keyboard::Key;
	switch (key)
	{
	case Key::G:
		m_debug.grid = !m_debug.grid;
		return true;
	case Key::F:
		m_debug.radiusEat = !m_debug.radiusEat;
		return true;
	case Key::E:
		m_debug.reach = !m_debug.reach;
		return true;
	case Key::T:
		m_debug.danger = !m_debug.danger;
		return true;
	default:
		return false;
	}
}

bool Application::HandleSimulationKey(const sf::Keyboard::Key key)
{
	using Key = sf::Keyboard::Key;
	switch (key)
	{
	case Key::Space:
		m_clock.paused = !m_clock.paused;
		return true;
	case Key::N:
		if (m_clock.paused)
		{
			m_world.Update();
		}
		return true;
	case Key::R:
		Restart();
		return true;
	case Key::Left:
		m_clock.speed = std::max(MIN_SIMULATION_SPEED, m_clock.speed / SPEED_FACTOR);
		return true;
	case Key::Right:
		m_clock.speed = std::min(MAX_SIMULATION_SPEED, m_clock.speed * SPEED_FACTOR);
		return true;
	default:
		return false;
	}
}

bool Application::HandlePresetKey(const sf::Keyboard::Key key)
{
	using Key = sf::Keyboard::Key;
	switch (key)
	{
	case Key::Num1:
		m_selected = 0;
		return true;
	case Key::Num2:
		m_selected = 1;
		return true;
	case Key::Num3:
		m_selected = 2;
		return true;
	case Key::Up:
		++m_counts[m_selected];
		return true;
	case Key::Down:
		m_counts[m_selected] = std::max(0, m_counts[m_selected] - 1);
		return true;
	default:
		return false;
	}
}

void Application::HandleKey(const sf::Keyboard::Key key)
{
	if (HandleCameraKey(key) || HandleDebugKey(key) || HandleSimulationKey(key))
	{
		return;
	}
	HandlePresetKey(key);
}
