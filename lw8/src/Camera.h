//
// Created by Вадим Патрушев on 30.12.2026.
//

#ifndef OOD_LIFE_CAMERA_H
#define OOD_LIFE_CAMERA_H

#include "Model/Components/Position.h"

class Camera
{
public:
	double Zoom() const { return m_zoom; }
	Position Origin() const { return m_origin; }

	Position WorldPoint(Position cursor) const
	{
		return { m_origin.x + cursor.x / m_zoom, m_origin.y + cursor.y / m_zoom };
	}

	void ZoomAt(Position cursor, double factor)
	{
		auto before = WorldPoint(cursor);
		m_zoom = std::clamp(m_zoom * factor, 1., 8.);
		auto after = WorldPoint(cursor);
		Pan({ before.x - after.x, before.y - after.y });
	}

	void Pan(Position delta)
	{
		m_origin.x = std::clamp(m_origin.x + delta.x, 0., WIDTH - WIDTH / m_zoom);
		m_origin.y = std::clamp(m_origin.y + delta.y, 0., HEIGHT - HEIGHT / m_zoom);
	}

private:
	Position m_origin{};
	double m_zoom = 1;
};

#endif
