//
// Created by Вадим Патрушев on 30.12.2026.
//

#ifndef OOD_LIFE_CAMERA_H
#define OOD_LIFE_CAMERA_H

#include "Model/Components/Position.h"

class Camera
{
public:
	double Zoom() const
	{
		return m_zoom;
	}

	Position Origin() const
	{
		return m_origin;
	}

	Position WorldPoint(const Position cursor) const
	{
		return { m_origin.x + cursor.x / m_zoom, m_origin.y + cursor.y / m_zoom };
	}

	void ZoomAt(const Position cursor, const double focus)
	{
		const auto before = WorldPoint(cursor);
		m_zoom = std::clamp(m_zoom * focus, MIN_ZOOM, MAX_ZOOM);
		const auto after = WorldPoint(cursor);
		Step({ before.x - after.x, before.y - after.y });
	}

	void Step(const Position delta)
	{
		m_origin.x = std::clamp(m_origin.x + delta.x, 0., WIDTH - WIDTH / m_zoom);
		m_origin.y = std::clamp(m_origin.y + delta.y, 0., HEIGHT - HEIGHT / m_zoom);
	}

private:
	static constexpr auto MIN_ZOOM = 1.;
	static constexpr auto MAX_ZOOM = 8.;
	Position m_origin{};
	double m_zoom = MIN_ZOOM;
};

#endif
