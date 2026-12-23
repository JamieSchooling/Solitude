#pragma once

#include <utility>
#include <vector>

#include "ECS/Entity.h"

class IComponentStorage
{
public:
	virtual ~IComponentStorage() = default;

	virtual size_t Size() = 0;
	virtual void Remove(Entity entity) = 0;
	virtual bool Contains(Entity entity) const = 0;
	virtual void* GetRaw(Entity entity) = 0;
	virtual Entity GetEntity(size_t index) const = 0;
};

template <typename T>
class ComponentStorage : public IComponentStorage
{
public:
	size_t Size() override
	{
		return m_componentSet.size();
	}

	template<typename... Args>
	T& Emplace(Entity entity, Args&&... args)
	{
		m_entitySet.push_back(entity);
		T& component = m_componentSet.emplace_back(std::forward<Args>(args)...);

		if (m_sparseSet.size() <= entity)
		{
			m_sparseSet.resize(static_cast<size_t>(entity) + 1);
		}

		m_sparseSet[entity] = m_componentSet.size() - 1;
		return component;
	}

	void* GetRaw(Entity entity) override
	{
		size_t index = m_sparseSet.at(entity);
		return &m_componentSet[index];
	}

	T& Get(Entity entity)
	{
		size_t index = m_sparseSet[entity];
		return m_componentSet[index];
	}

	void Remove(Entity entity) override
	{
		if (!Contains(entity)) return;

		size_t index = m_sparseSet[entity];
		size_t last = m_componentSet.size() - 1;

		m_componentSet[index] = std::move(m_componentSet[last]);
		m_entitySet[index] = m_entitySet[last];

		m_sparseSet[m_entitySet[index]] = index;

		m_componentSet.pop_back();
		m_entitySet.pop_back();

		m_sparseSet[entity] = 0;
	}

	bool Contains(Entity entity) const override
	{
		if (entity >= m_sparseSet.size()) return false;

		size_t denseIdx = m_sparseSet[entity];
		return (denseIdx < m_entitySet.size()) && (m_entitySet[denseIdx] == entity);
	}

	Entity GetEntity(size_t index) const override
	{
		return m_entitySet[index];
	}

private:
	std::vector<T> m_componentSet;
	std::vector<Entity> m_entitySet;
	std::vector<size_t> m_sparseSet;
};