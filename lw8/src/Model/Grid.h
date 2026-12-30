//
// Created by Вадим Патрушев on 27.12.2026.
//

#ifndef OOD_GRID_H
#define OOD_GRID_H

#include "Components/Position.h"
#include "Registry.h"
#include <array>
#include <unordered_map>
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
	static int Column(const double x)
	{
		return std::clamp(int(x / CELL_SIZE), 0, COLUMNS - 1);
	}

	static int Row(const double y)
	{
		return std::clamp(int(y / CELL_SIZE), 0, ROWS - 1);
	}

	static int Index(const Position p)
	{
		return Row(p.y) * COLUMNS + Column(p.x);
	}

	void Insert(const Entity entity, const Position position)
	{
		m_cells[Index(position)].push_back({ entity, position });
	}

	void Remove(const Entity entity, const Position position)
	{
		auto& cell = m_cells[Index(position)];
		const auto slot = FindSlot(cell, entity);
		if (slot == cell.size())
		{
			return;
		}
		cell[slot] = cell.back();
		if (const auto it = m_slots.find(cell[slot].entity); it != m_slots.end())
		{
			it->second = slot;
		}
		cell.pop_back();
		m_slots.erase(entity);
	}

	void Move(const Entity entity, const Position from, const Position to)
	{
		if (from == to)
		{
			return;
		}
		if (Index(from) == Index(to))
		{
			auto& cell = m_cells[Index(from)];
			auto slot = FindSlot(cell, entity);
			if (slot < cell.size())
			{
				cell[slot].position = to;
				return;
			}
		}
		Remove(entity, from);
		Insert(entity, to);
	}

	void Update(Registry& registry)
	{
		registry.UpdateChanges<Position>([&](Entity entity, const auto& previous, const Position* current) {
			if (previous && current)
			{
				Move(entity, *previous, *current);
			}
			else if (previous)
			{
				Remove(entity, *previous);
			}
			else if (current)
			{
				Insert(entity, *current);
			}
		});
	}

	void Rebuild(const Registry& registry)
	{
		m_slots.clear();
		for (auto& cell : m_cells)
		{
			cell.clear();
		}
		registry.Each<Position>([&](Entity entity, Position position) {
			Insert(entity, position);
		});
	}

	template <typename Visitor>
	void Visit(const Position center, const double radius, Visitor visit) const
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
	std::size_t FindSlot(const std::vector<Entry>& cell, const Entity entity)
	{
		if (const auto it = m_slots.find(entity); it != m_slots.end() && it->second < cell.size() && cell[it->second].entity == entity)
		{
			return it->second;
		}
		for (std::size_t i = 0; i < cell.size(); ++i)
		{
			if (cell[i].entity == entity)
			{
				m_slots[entity] = i;
				return i;
			}
		}
		return cell.size();
	}

	std::unordered_map<Entity, std::size_t> m_slots;
	std::array<std::vector<Entry>, COLUMNS * ROWS> m_cells;
};
#endif
