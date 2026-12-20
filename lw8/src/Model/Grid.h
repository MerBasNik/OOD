#ifndef OOD_GRID_H
#define OOD_GRID_H

#include "Components.h"
#include <array>

class Grid
{
public:
	static constexpr int CELL_SIZE = 10;
	static constexpr int COLUMNS = int(WIDTH) / CELL_SIZE;
	static constexpr int ROWS = int(HEIGHT) / CELL_SIZE;
	static int Column(double x) { return std::clamp(int(x / CELL_SIZE), 0, COLUMNS - 1); }
	static int Row(double y) { return std::clamp(int(y / CELL_SIZE), 0, ROWS - 1); }
	static int Index(Position p) { return Row(p.y) * COLUMNS + Column(p.x); }

	void Rebuild(const Organisms& organisms)
	{
		for (auto& cell : m_cells)
		{
			cell.clear();
		}
		for (auto id : organisms.Select<Position>())
		{
			m_cells[Index(organisms.Get<Position>(id))].push_back(id);
		}
	}

	template <typename Visitor>
	void Visit(const Organisms& organisms, Position center, double radius, Visitor visit) const
	{
		for (int y = Row(center.y - radius); y <= Row(center.y + radius); ++y)
		{
			for (int x = Column(center.x - radius); x <= Column(center.x + radius); ++x)
			{
				for (auto id : m_cells[y * COLUMNS + x])
				{
					auto p = organisms.Get<Position>(id);
					double distance = Distance(center, p);
					if (distance <= radius)
					{
						visit(id, p, distance);
					}
				}
			}
		}
	}

private:
	std::array<std::vector<Entity>, COLUMNS * ROWS> m_cells;
};
#endif
