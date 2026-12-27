#pragma once

#include "ecs/component_storage.h"
#include "ecs/component_registry.h"
#include "reflection/type_id.h"

#include <memory>
#include <unordered_map>

class Registry
{
public:
	void clear()
	{
		m_next_entity = 0;
		m_entities.clear();
		m_sparse.clear();
		m_component_storages.clear();
	}

	Entity create()
	{
		Entity e = m_next_entity++;
		m_sparse.resize(m_next_entity);
		m_sparse[e] = m_entities.size();
		m_entities.push_back(e);
		return e;
	}

	void destroy(Entity entity)
	{
		size_t index = m_sparse[entity];
		size_t last = m_entities.size() - 1;

		m_entities[index] = std::move(m_entities[last]);

		m_entities.pop_back();

		m_sparse[entity] = 0;
		for (auto& [type, storage] : m_component_storages)
		{
			storage->remove(entity);
		}
	}

	void* emplace(TypeID type, Entity entity)
	{
		IComponentStorage* storage = get_storage(type);
		if (storage)
		{
			return storage->emplace_(entity);
		}
		return nullptr;
	}

	template<typename T, typename... Args>
	T& emplace(Entity entity, Args&&... args)
	{
		return get_storage<T>().emplace(entity, std::forward<Args>(args)...);
	}

	template<typename T>
	void remove(Entity entity)
	{
		get_storage<T>().remove(entity);
	}

	template<typename T>
	bool has(Entity entity)
	{
		return get_storage<T>().contains(entity);
	}

	template<typename T>
	T& get(Entity entity)
	{
		return get_storage<T>().get(entity);
	}

	template<typename... Components, typename Func>
	void each(Func&& func)
	{
		IComponentStorage* smallest = nullptr;
		(check_smallest<Components>(smallest), ...);

		if (!smallest) { return; }

		for (size_t i = 0; i < smallest->size(); ++i)
		{
			Entity entity = smallest->get_entity(i);

			if (!(get_storage<Components>().contains(entity) && ...))
				continue;

			func(entity, get_storage<Components>().get(entity)...);
		}
	}

	size_t component_count(Entity entity)
	{
		size_t count = 0;
		for (auto& [type, storage] : m_component_storages)
		{
			if (storage->contains(entity))
			{
				count++;
			}
		}
		return count;
	}

	std::vector<Entity> entities() const
	{
		return m_entities;
	}

	std::unordered_map<TypeID, void*> all_components_on(Entity entity)
	{
		std::unordered_map<TypeID, void*> components;
		for (auto& [type, storage] : m_component_storages)
		{
			if (storage->contains(entity))
			{
				components[type] = storage->get_raw(entity);
			}
		}
		return components;
	}

private:
	std::unordered_map<TypeID, std::unique_ptr<IComponentStorage>> m_component_storages;
	std::vector<Entity> m_entities;
	std::vector<size_t> m_sparse;
	Entity m_next_entity = 0;

	IComponentStorage* get_storage(TypeID type)
	{
		auto it = m_component_storages.find(type);

		if (it == m_component_storages.end())
		{
			auto factory = ComponentRegistry::get(type);
			if (!factory)
			{
				return nullptr;
			}
			std::unique_ptr<IComponentStorage> storage = factory();
			auto* ptr = storage.get();
			m_component_storages.emplace(type, std::move(storage));
			return ptr;
		}

		return it->second.get();
	}

	template<typename T>
	ComponentStorage<T>& get_storage()
	{
		TypeID type = get_type_id<T>();

		auto it = m_component_storages.find(type);

		if (it == m_component_storages.end())
		{
			auto storage = std::make_unique<ComponentStorage<T>>();
			auto* ptr = storage.get();

			m_component_storages.emplace(type, std::move(storage));

			return *ptr;
		}

		return static_cast<ComponentStorage<T>&>(*it->second);
	}

	template<typename T>
	void check_smallest(IComponentStorage*& smallest)
	{
		auto* storage = &get_storage<T>();

		if (!smallest || storage->size() < smallest->size())
		{
			smallest = storage;
		}
	}
};