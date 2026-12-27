//
// Created by Вадим Патрушев on 27.12.2026.
//

#ifndef OOD_LIFE_REGISTRY_H
#define OOD_LIFE_REGISTRY_H

#include <map>
#include <memory>
#include <set>
#include <stdexcept>
#include <tuple>
#include <typeindex>
#include <unordered_map>
#include <utility>
#include <vector>

using Entity = unsigned long long;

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
		std::map<Entity, T> values;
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

public:
	bool IsEntityAliveUnchecked(Entity entity) const noexcept { return m_entities.contains(entity); }
	Entity CreateEntity()
	{
		m_entities.insert(++m_lastId);
		return m_lastId;
	}

	Entity CloneEntity(Entity source)
	{
		RequireAlive(source);
		auto child = CreateEntity();
		for (auto& [_, storage] : m_componentStorages)
		{
			storage->Copy(source, child);
		}
		return child;
	}

	void DestroyEntity(Entity entity)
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
		auto& values = GetOrCreateComponentStorage<T>().values;
		return values.insert_or_assign(entity, std::move(value)).first->second;
	}

	template <typename T>
	void RemoveComponent(Entity entity)
	{
		if (auto it = m_componentStorages.find(typeid(T)); it != m_componentStorages.end())
		{
			it->second->Remove(entity);
		}
	}

	template <typename T>
	T* FindComponent(Entity entity)
	{
		return const_cast<T*>(std::as_const(*this).FindComponent<T>(entity));
	}

	template <typename T>
	const T* FindComponent(Entity entity) const
	{
		auto storage = FindComponentStorage<T>();
		if (!storage)
		{
			return nullptr;
		}
		auto it = storage->values.find(entity);
		return it == storage->values.end() ? nullptr : &it->second;
	}

	template <typename T>
	bool HasComponent(Entity entity) const { return FindComponent<T>(entity) != nullptr; }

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

	// Изменения состава сущностей откладываем до завершения Each.
	template <typename First, typename... Rest, typename Function>
	void Each(Function&& visit) const
	{
		if (auto storage = FindComponentStorage<First>())
		{
			for (const auto& [entity, first] : storage->values)
			{
				const auto components = std::tuple{ FindComponent<Rest>(entity)... };
				std::apply([&](const auto*... rest) {
					if (((rest != nullptr) && ...))
					{
						visit(entity, first, *rest...);
					}
				},
					components);
			}
		}
	}

	template <typename First, typename... Rest, typename Function>
	void Each(Function&& visit)
	{
		std::as_const(*this).Each<First, Rest...>([&](Entity entity, const First& first, const Rest&... rest) {
			visit(entity, const_cast<First&>(first), const_cast<Rest&>(rest)...);
		});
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
	ComponentStorage<T>& GetOrCreateComponentStorage()
	{
		auto& storage = m_componentStorages[typeid(T)];
		if (!storage)
		{
			storage = std::make_unique<ComponentStorage<T>>();
		}
		return static_cast<ComponentStorage<T>&>(*storage);
	}

	void RequireAlive(Entity entity) const
	{
		if (!IsEntityAliveUnchecked(entity))
		{
			throw std::out_of_range("Unknown entity");
		}
	}
	Entity m_lastId = 0;
	std::set<Entity> m_entities;
	std::unordered_map<std::type_index, std::unique_ptr<IComponentStorage>> m_componentStorages;
};

#endif
