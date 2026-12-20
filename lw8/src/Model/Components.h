#ifndef OOD_COMPONENTS_H
#define OOD_COMPONENTS_H

#include "Registry.h"
#include <algorithm>
#include <cmath>

inline constexpr double WIDTH = 240, HEIGHT = 160, DT = 0.05;
struct Position
{
	double x, y;
	bool operator==(const Position&) const = default;
};
inline Position Clamp(Position p)
{
	return { std::clamp(p.x, 0., WIDTH), std::clamp(p.y, 0., HEIGHT) };
}
inline double Distance(Position a, Position b)
{
	return std::hypot(a.x - b.x, a.y - b.y);
}
struct Energy
{
	double current, maximum;
};
struct Photosynthesis
{
	double rate;
};
struct Metabolism
{
	double rate;
};
struct Movement
{
	double speed, cost;
};
struct Velocity
{
	double x = 0, y = 0, remaining = 0;
};
enum class Food
{
	Plant,
	Animal
};
struct FoodSource
{
	Food kind;
};
struct Diet
{
	Food kind;
	double sight, reach, rate;
};
struct Flee
{
	double radius, speed;
};
enum class Method
{
	Division,
	Birth
};
struct Reproduction
{
	Method method;
	double threshold, interval, radius;
	double elapsed = 0;
};
using Organisms = Registry<Position, Energy, Photosynthesis, Metabolism, Movement, Velocity, FoodSource, Diet, Flee, Reproduction>;
#endif
