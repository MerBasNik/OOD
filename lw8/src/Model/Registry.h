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

		const T& GetValue(const Entry& entry) const
		{
			return entry.value;
		}

		T& GetValue(Entry& entry)
		{
			Track(entry);
			return entry.value;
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
			return &GetValue(*it->second);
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
	struct StorageFor
	{
		using Type = ComponentStorage<T>;
	};

	template <typename T>
	struct StorageFor<const T>
	{
		using Type = const ComponentStorage<T>;
	};

	template <typename T>
	using Storage = typename StorageFor<T>::Type;

	template <typename T>
	const Storage<T>* FindComponentStorage() const
	{
		auto it = m_componentStorages.find(typeid(T));
		if (it == m_componentStorages.end())
		{
			return nullptr;
		}
		return static_cast<const Storage<T>*>(it->second.get());
	}

	template <typename T>
	Storage<T>* FindComponentStorage()
	{
		auto it = m_componentStorages.find(typeid(T));
		if (it == m_componentStorages.end())
		{
			return nullptr;
		}
		return static_cast<Storage<T>*>(it->second.get());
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

	template <typename... Required, typename Function>
	void Each(Function&& visit) const
	{
		EachImpl(visit, FindComponentStorage<Required>()...);
	}

	template <typename... Required, typename Function>
	void Each(Function&& visit)
	{
		EachImpl(visit, FindComponentStorage<Required>()...);
	}

	template <typename... Required>
	std::vector<Entity> Select() const
	{
		std::vector<Entity> ids;
		Each<Required...>([&](Entity entity, const auto&...) { ids.push_back(entity); });
		return ids;
	}

private:
	void EachImpl(auto& visit) const
	{
		for (Entity entity : m_entities)
		{
			visit(entity);
		}
	}

	static void EachImpl(auto& visit, auto* first, auto*... others)
	{
		if (!first || ((!others) || ...))
		{
			return;
		}
		for (auto& entry : first->values)
		{
			auto invoke = [&](auto*... components) {
				if ((components && ...))
				{
					visit(entry.entity, first->GetValue(entry), *components...);
				}
			};
			invoke(others->Find(entry.entity)...);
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
	Entity m_lastId = 0;
	std::set<Entity> m_entities;
	std::unordered_map<std::type_index, std::unique_ptr<IComponentStorage>> m_componentStorages;
};

#endif
