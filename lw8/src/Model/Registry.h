//
// Created by Вадим Патрушев on 27.12.2026.
//

#ifndef OOD_LIFE_REGISTRY_H
#define OOD_LIFE_REGISTRY_H

#include "Entity.h"
#include <map>
#include <memory>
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
		std::map<Entity, T> values;

		const T* Find(Entity entity) const
		{
			auto it = values.find(entity);
			return it == values.end() ? nullptr : &it->second;
		}

		T* Find(Entity entity)
		{
			return const_cast<T*>(std::as_const(*this).Find(entity));
		}

		void Remove(Entity entity) override { values.erase(entity); }
		void Copy(Entity source, Entity target) override
		{
			if (auto it = values.find(source); it != values.end())
			{
				values.emplace(target, it->second);
			}
		}
	};

	template <typename T>
	const ComponentStorage<T>* FindComponentStorage() const
	{
		auto it = m_componentStorages.find(typeid(T));
		return it == m_componentStorages.end() ? nullptr : static_cast<const ComponentStorage<T>*>(it->second.get());
	}

	template <typename T>
	ComponentStorage<T>* FindComponentStorage()
	{
		return const_cast<ComponentStorage<T>*>(std::as_const(*this).FindComponentStorage<T>());
	}

public:
	Entity CreateEntity()
	{
		RequireStructuralChangeAllowed();
		m_entities.insert(++m_lastId);
		return m_lastId;
	}

	Entity CloneEntity(Entity source)
	{
		RequireAlive(source);
		auto child = CreateEntity();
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

	void DestroyEntity(Entity entity)
	{
		RequireStructuralChangeAllowed();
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
		RequireStructuralChangeAllowed();
		RequireAlive(entity);
		auto& values = GetOrCreateComponentStorage<T>().values;
		return values.insert_or_assign(entity, std::move(value)).first->second;
	}

	template <typename T>
	void RemoveComponent(Entity entity)
	{
		RequireStructuralChangeAllowed();
		if (auto it = m_componentStorages.find(typeid(T)); it != m_componentStorages.end())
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
	bool HasComponent(Entity entity) const
	{
		return FindComponent<T>(entity) != nullptr;
	}

	template <typename T>
	const T& GetComponent(Entity entity) const
	{
		if (auto value = FindComponent<T>(entity))
		{
			return *value;
		}
		throw std::out_of_range("Missing component");
	}

	template <typename T>
	T& GetComponent(Entity entity)
	{
		return const_cast<T&>(std::as_const(*this).GetComponent<T>(entity));
	}

	template <typename First, typename... Rest, typename Function>
	void Each(Function&& visit) const
	{
		EachImpl(visit, FindComponentStorage<First>(), FindComponentStorage<Rest>()...);
	}

	template <typename First, typename... Rest, typename Function>
	void Each(Function&& visit)
	{
		EachImpl(visit, FindComponentStorage<First>(), FindComponentStorage<Rest>()...);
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

	void RequireStructuralChangeAllowed() const
	{
		if (m_iterationDepth != 0)
		{
			throw std::logic_error("Cannot change registry structure during Each");
		}
	}

	void EachImpl(auto& visit, auto* first, auto*... others) const
	{
		if (!first || ((others == nullptr) || ...))
		{
			return;
		}
		IterationGuard guard(m_iterationDepth);
		for (auto& [entity, value] : first->values)
		{
			auto invoke = [&](auto*... components) {
				if (((components != nullptr) && ...))
				{
					visit(entity, value, *components...);
				}
			};
			invoke(others->Find(entity)...);
		}
	}

	template <typename T>
	ComponentStorage<T>& GetOrCreateComponentStorage()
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
