//
// Created by Вадим Патрушев on 28.12.2026.
//

#include "../Components/Energy.h"
#include "../Components/Motion.h"
#include "../Components/Orientation.h"
#include "../Components/Trail.h"
#include "../Components/Velocity.h"
#include "Systems.h"
#include <cmath>

constexpr auto FOOTPRINT_OFFSET = 0.65;

static void UpdateTrail(Trail& trail, const Position start, const Position end, const double distance)
{
	for (auto& print : trail.prints)
	{
		print.time = std::max(0., print.time - DT);
	}
	constexpr double stride = 2.5;
	trail.distance += distance;
	if (trail.distance < stride)
	{
		return;
	}
	trail.distance = std::fmod(trail.distance, stride);
	const double angle = std::atan2(end.y - start.y, end.x - start.x);
	const double side = trail.next % 2 == 0 ? FOOTPRINT_OFFSET : -FOOTPRINT_OFFSET;
	const Position point{ end.x - side * std::sin(angle), end.y + side * std::cos(angle) };
	trail.prints[trail.next] = { Clamp(point), angle, Trail::lifetime };
	trail.next = (trail.next + 1) % trail.prints.size();
}

void UpdateMovement(Registry& registry)
{
	registry.Each<Position, Energy, Motion, Velocity>([&](
		const Entity entity,
		Position& p,
		Energy& energy,
		const Motion& movement,
		const Velocity& v
	) {
		const auto next = Clamp({ p.x + v.x * DT, p.y + v.y * DT });
		const double distance = Distance(p, next);
		if (const auto orientation = registry.FindComponent<Orientation>(entity); orientation && next.x != p.x)
		{
			orientation->facingLeft = next.x < p.x;
		}
		if (const auto trail = registry.FindComponent<Trail>(entity))
		{
			UpdateTrail(*trail, p, next, distance);
		}
		energy.current = std::max(0., energy.current - distance * movement.cost);
		p = next;
	});
}
