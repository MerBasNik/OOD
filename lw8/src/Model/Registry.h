//
// Created by Вадим Патрушев on 27.12.2026.
//

#ifndef OOD_LIFE_REGISTRY_H
#define OOD_LIFE_REGISTRY_H

#include "Entity.h"
#include <list>
#include <memory>
#include <optional>
#include <set>
#include <stdexcept>
#include <type_traits>
#include <typeindex>
#include <unordered_map>
#include <utility>
#include <vector>

class Registry
{
	struct IComponentStorage
	{
		virtual ~IComponentStorage() = default;
		virtual void Remove(Entity entity) = 0;
		virtual void Copy(Entity source, Entity target) = 0;
	};

	template <typename T>
	struct ComponentStorage final : IComponentStorage
	{
		static_assert(std::is_same_v<T, std::remove_cvref_t<T>>, "Component type must be unqualified");
		struct Entry
		{
			Entity entity;
			T value;
			std::optional<std::size_t> change;
		};
		struct Change
		{
			Entity entity;
			std::optional<T> previous;
			Entry* current;
		};
		using Values = std::list<Entry>;
		Values values;
		std::unordered_map<Entity, typename Values::iterator> lookup;
		std::optional<std::vector<Change>> changes;

		void Track(Entry& entry)
		{
			if (changes && !entry.change)
			{
				entry.change = changes->size();
				changes->push_back({ entry.entity, entry.value, &entry });
			}
		}

		const T* Find(Entity entity) const
		{
			auto it = lookup.find(entity);
			return it == lookup.end() ? nullptr : &it->second->value;
		}

		T* Find(Entity entity)
		{
			auto it = lookup.find(entity);
			if (it == lookup.end())
			{
				return nullptr;
			}
			Track(*it->second);
			return &it->second->value;
		}

		T& Set(Entity entity, T value)
		{
			if (auto* existing = Find(entity))
			{
				return *existing = std::move(value);
			}
			auto& entry = values.emplace_back(Entry{ entity, std::move(value), {} });
			lookup.emplace(entity, std::prev(values.end()));
			if (changes)
			{
				entry.change = changes->size();
				changes->push_back({ entity, std::nullopt, &entry });
			}
			return entry.value;
		}

		void Remove(Entity entity) override
		{
			if (auto it = lookup.find(entity); it != lookup.end())
			{
				auto& entry = *it->second;
				if (changes)
				{
					Track(entry);
					(*changes)[*entry.change].current = nullptr;
				}
				values.erase(it->second);
				lookup.erase(it);
			}
		}

		void Copy(Entity source, const Entity target) override
		{
			if (auto* value = std::as_const(*this).Find(source))
			{
				Set(target, *value);
			}
		}
	};

	template <typename T>
	const ComponentStorage<T>* FindComponentStorage() const
	{
		const auto it = m_componentStorages.find(typeid(T));
		return it == m_componentStorages.end() ? nullptr : static_cast<const ComponentStorage<T>*>(it->second.get());
	}

	template <typename T>
	ComponentStorage<T>* FindComponentStorage()
	{
		return const_cast<ComponentStorage<T>*>(std::as_const(*this).FindComponentStorage<T>());
	}

public:
	template <typename T>
	void TrackChanges()
	{
		auto& storage = GetComponentStorage<T>();
		if (!storage.changes)
		{
			storage.changes.emplace();
			for (auto& entry : storage.values)
			{
				entry.change = storage.changes->size();
				storage.changes->push_back({ entry.entity, std::nullopt, &entry });
			}
		}
	}

	template <typename T, typename Visitor>
	void UpdateChanges(Visitor visit)
	{
		auto& storage = GetComponentStorage<T>();
		auto& changes = storage.changes.value();
		for (const auto& [entity, previous, current] : changes)
		{
			visit(entity, previous, current ? &std::as_const(current->value) : nullptr);
			if (current)
			{
				current->change.reset();
			}
		}
		changes.clear();
	}

	Entity CreateEntity()
	{
		m_entities.insert(++m_lastId);
		return m_lastId;
	}

	Entity CloneEntity(const Entity source)
	{
		RequireAlive(source);
		const auto child = CreateEntity();
		try
		{
			for (auto& [_, storage] : m_componentStorages)
			{
				storage->Copy(source, child);
			}
		}
		catch (...)
		{
			DestroyEntity(child);
			throw;
		}
		return child;
	}

	void DestroyEntity(const Entity entity)
	{
		if (m_entities.erase(entity))
		{
			for (auto& [_, storage] : m_componentStorages)
			{
				storage->Remove(entity);
			}
		}
	}

	template <typename T>
	T& AddComponent(Entity entity, T value)
	{
		RequireAlive(entity);
		return GetComponentStorage<T>().Set(entity, std::move(value));
	}

	template <typename T>
	void RemoveComponent(const Entity entity)
	{
		if (const auto it = m_componentStorages.find(typeid(T)); it != m_componentStorages.end())
		{
			it->second->Remove(entity);
		}
	}

	template <typename T>
	T* FindComponent(Entity entity)
	{
		auto* storage = FindComponentStorage<T>();
		return storage ? storage->Find(entity) : nullptr;
	}

	template <typename T>
	const T* FindComponent(Entity entity) const
	{
		auto* storage = FindComponentStorage<T>();
		return storage ? storage->Find(entity) : nullptr;
	}

	template <typename T>
	bool HasComponent(const Entity entity) const
	{
		return FindComponent<T>(entity) != nullptr;
	}

	template <typename T>
	const T& GetComponent(const Entity entity) const
	{
		if (auto value = FindComponent<T>(entity))
		{
			return *value;
		}
		throw std::out_of_range("Missing component");
	}

	template <typename T>
	T& GetComponent(const Entity entity)
	{
		if (auto value = FindComponent<T>(entity))
		{
			return *value;
		}
		throw std::out_of_range("Missing component");
	}

	template <typename First, typename... Rest, typename Function>
	void Each(Function&& visit) const
	{
		EachImpl(visit, FindComponentStorage<std::remove_const_t<First>>(), FindComponentStorage<std::remove_const_t<Rest>>()...);
	}

	template <typename First, typename... Rest, typename Function>
	void Each(Function&& visit)
	{
		EachImpl(visit, QueryStorage<First>(), QueryStorage<Rest>()...);
	}

	template <typename... Required>
	std::vector<Entity> Select() const
	{
		if constexpr (sizeof...(Required) == 0)
		{
			return { m_entities.begin(), m_entities.end() };
		}
		else
		{
			std::vector<Entity> ids;
			Each<Required...>([&](Entity entity, const auto&...) { ids.push_back(entity); });
			return ids;
		}
	}

private:
	template <typename T>
	auto* QueryStorage()
	{
		if constexpr (std::is_const_v<T>)
		{
			return std::as_const(*this).FindComponentStorage<std::remove_const_t<T>>();
		}
		else
		{
			return FindComponentStorage<T>();
		}
	}

	struct IterationGuard
	{
		unsigned& depth;
		explicit IterationGuard(unsigned& counter)
			: depth(counter)
		{
			++depth;
		}
		~IterationGuard() { --depth; }
	};

	void EachImpl(auto& visit, auto* first, auto*... others) const
	{
		if (!first || ((others == nullptr) || ...))
		{
			return;
		}
		IterationGuard guard(m_iterationDepth);
		for (auto& entry : first->values)
		{
			auto entity = entry.entity;
			auto invoke = [&](auto*... components) {
				if (((components != nullptr) && ...))
				{
					if constexpr (!std::is_const_v<std::remove_reference_t<decltype(*first)>>)
					{
						first->Track(entry);
					}
					visit(entity, entry.value, *components...);
				}
			};
			invoke(others->Find(entity)...);
		}
	}

	template <typename T>
	ComponentStorage<T>& GetComponentStorage()
	{
		if (auto* storage = FindComponentStorage<T>())
		{
			return *storage;
		}
		auto storage = std::make_unique<ComponentStorage<T>>();
		auto& result = *storage;
		m_componentStorages.emplace(typeid(T), std::move(storage));
		return result;
	}

	void RequireAlive(Entity entity) const
	{
		if (!m_entities.contains(entity))
		{
			throw std::out_of_range("Unknown entity");
		}
	}
	mutable unsigned m_iterationDepth = 0;
	Entity m_lastId = 0;
	std::set<Entity> m_entities;
	std::unordered_map<std::type_index, std::unique_ptr<IComponentStorage>> m_componentStorages;
};

#endif
