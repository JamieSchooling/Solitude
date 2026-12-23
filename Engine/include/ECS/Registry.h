#pragma once

#include "ECS/ComponentStorage.h"
#include "Reflection/TypeID.h"

#include <memory>
#include <unordered_map>

class Registry
{
public:
	void Clear()
	{
		m_nextEntity = 0;
		m_entities.clear();
		m_sparse.clear();
		m_componentStorages.clear();
	}

	Entity Create()
	{
		Entity e = m_nextEntity++;
		m_sparse.resize(m_nextEntity);
		m_sparse[e] = m_entities.size();
		m_entities.push_back(e);
		return e;
	}

	void Destroy(Entity entity)
	{
		size_t index = m_sparse[entity];
		size_t last = m_entities.size() - 1;

		m_entities[index] = std::move(m_entities[last]);

		m_entities.pop_back();

		m_sparse[entity] = 0;
		for (auto& [type, storage] : m_componentStorages)
		{
			storage->Remove(entity);
		}
	}

	template<typename T, typename... Args>
	T& Emplace(Entity entity, Args&&... args)
	{
		return GetStorage<T>().Emplace(entity, std::forward<Args>(args)...);
	}

	template<typename T>
	void Remove(Entity entity)
	{
		GetStorage<T>().Remove(entity);
	}

	template<typename T>
	bool Has(Entity entity)
	{
		return GetStorage<T>().Contains(entity);
	}

	template<typename T>
	T& Get(Entity entity)
	{
		return GetStorage<T>().Get(entity);
	}

	template<typename... Components, typename Func>
	void Each(Func&& func)
	{
		IComponentStorage* smallest = nullptr;
		(CheckSmallest<Components>(smallest), ...);

		if (!smallest)
			return;

		for (size_t i = 0; i < smallest->Size(); ++i)
		{
			Entity entity = smallest->GetEntity(i);

			if (!(GetStorage<Components>().Contains(entity) && ...))
				continue;

			func(entity, GetStorage<Components>().Get(entity)...);
		}
	}

	size_t ComponentCount(Entity entity)
	{
		size_t count = 0;
		for (auto& [type, storage] : m_componentStorages)
		{
			if (storage->Contains(entity))
			{
				count++;
			}
		}
		return count;
	}

	std::vector<Entity> Entities() const
	{
		return m_entities;
	}

	std::unordered_map<TypeID, void*> AllComponentsOn(Entity entity)
	{
		std::unordered_map<TypeID, void*> components;
		for (auto& [type, storage] : m_componentStorages)
		{
			if (storage->Contains(entity))
			{
				components[type] = storage->GetRaw(entity);
			}
		}
		return components;
	}

private:
	std::unordered_map<TypeID, std::unique_ptr<IComponentStorage>> m_componentStorages;
	std::vector<Entity> m_entities;
	std::vector<size_t> m_sparse;
	Entity m_nextEntity = 0;

	template<typename T>
	ComponentStorage<T>& GetStorage()
	{
		TypeID type = GetTypeID<T>();

		auto it = m_componentStorages.find(type);

		if (it == m_componentStorages.end())
		{
			auto storage = std::make_unique<ComponentStorage<T>>();
			auto* ptr = storage.get();

			m_componentStorages.emplace(type, std::move(storage));

			return *ptr;
		}

		return static_cast<ComponentStorage<T>&>(*it->second);
	}

	template<typename T>
	void CheckSmallest(IComponentStorage*& smallest)
	{
		auto* storage = &GetStorage<T>();

		if (!smallest || storage->Size() < smallest->Size())
			smallest = storage;
	}
};