//
// Created by Вадим Патрушев on 27.12.2026.
//

#ifndef OOD_GRID_H
#define OOD_GRID_H

#include "Components/Position.h"
#include "Registry.h"
#include <array>
#include <vector>

class Grid
{
	struct Entry
	{
		Entity entity;
		Position position;
	};

public:
	static constexpr int CELL_SIZE = 10;
	static constexpr int COLUMNS = int(WIDTH) / CELL_SIZE;
	static constexpr int ROWS = int(HEIGHT) / CELL_SIZE;
	static int Column(double x)
	{
		return std::clamp(int(x / CELL_SIZE), 0, COLUMNS - 1);
	}

	static int Row(double y)
	{
		return std::clamp(int(y / CELL_SIZE), 0, ROWS - 1);
	}

	static int Index(Position p)
	{
		return Row(p.y) * COLUMNS + Column(p.x);
	}

	void Insert(Entity entity, Position position)
	{
		m_cells[Index(position)].push_back({ entity, position });
	}

	void Remove(Entity entity, Position position)
	{
		std::erase_if(m_cells[Index(position)], [entity](const Entry& entry) { return entry.entity == entity; });
	}

	void Rebuild(const Registry& registry)
	{
		for (auto& cell : m_cells)
		{
			cell.clear();
		}
		registry.Each<Position>([&](Entity entity, Position position) {
			Insert(entity, position);
		});
	}

	template <typename Visitor>
	void Visit(Position center, double radius, Visitor visit) const
	{
		for (int y = Row(center.y - radius); y <= Row(center.y + radius); ++y)
		{
			for (int x = Column(center.x - radius); x <= Column(center.x + radius); ++x)
			{
				for (const auto& [entity, p] : m_cells[y * COLUMNS + x])
				{
					double distance = Distance(center, p);
					if (distance <= radius)
					{
						visit(entity, p, distance);
					}
				}
			}
		}
	}

private:
	std::array<std::vector<Entry>, COLUMNS * ROWS> m_cells;
};
#endif
