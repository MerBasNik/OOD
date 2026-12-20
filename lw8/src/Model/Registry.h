#ifndef OOD_REGISTRY_H
#define OOD_REGISTRY_H

#include <map>
#include <optional>
#include <tuple>
#include <vector>

using Entity = unsigned long long;

template <typename... Components>
class Registry
{
public:
	Entity Create()
	{
		m_entities.try_emplace(++m_lastId);
		return m_lastId;
	}

	Entity Clone(Entity source)
	{
		m_entities.emplace(++m_lastId, m_entities.at(source));
		return m_lastId;
	}

	void Destroy(Entity id) { m_entities.erase(id); }

	template <typename T>
	T& Add(Entity id, T value)
	{
		return std::get<std::optional<T>>(m_entities.at(id)).emplace(value);
	}

	template <typename T>
	void Remove(Entity id)
	{
		std::get<std::optional<T>>(m_entities.at(id)).reset();
	}

	template <typename T>
	bool Has(Entity id) const
	{
		auto it = m_entities.find(id);
		return it != m_entities.end() && std::get<std::optional<T>>(it->second).has_value();
	}

	template <typename T>
	T& Get(Entity id)
	{
		return std::get<std::optional<T>>(m_entities.at(id)).value();
	}

	template <typename T>
	const T& Get(Entity id) const
	{
		return std::get<std::optional<T>>(m_entities.at(id)).value();
	}

	template <typename... Required>
	std::vector<Entity> Select() const
	{
		std::vector<Entity> result;
		result.reserve(m_entities.size());
		for (const auto& [id, row] : m_entities)
		{
			if ((std::get<std::optional<Required>>(row).has_value() && ...))
				result.push_back(id);
		}
		return result;
	}

private:
	Entity m_lastId = 0;
	std::map<Entity, std::tuple<std::optional<Components>...>> m_entities;
};
#endif
