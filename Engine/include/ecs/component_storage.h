#pragma once

#include <utility>
#include <vector>

#include "ecs/entity.h"

class IComponentStorage
{
public:
	virtual ~IComponentStorage() = default;

	virtual size_t size() = 0;
	virtual void remove(Entity entity) = 0;
	virtual void* emplace_(Entity entity) = 0;
	virtual bool contains(Entity entity) const = 0;
	virtual void* get_raw(Entity entity) = 0;
	virtual Entity get_entity(size_t index) const = 0;
};

template <typename T>
class ComponentStorage : public IComponentStorage
{
public:
	size_t size() override
	{
		return m_component_set.size();
	}

	void* emplace_(Entity entity) override
	{
		m_entity_set.push_back(entity);
		T& component = m_component_set.emplace_back();

		if (m_sparse_set.size() <= entity)
		{
			m_sparse_set.resize(static_cast<size_t>(entity) + 1);
		}

		m_sparse_set[entity] = m_component_set.size() - 1;
		return &component;
	}

	template<typename... Args>
	T& emplace(Entity entity, Args&&... args)
	{
		m_entity_set.push_back(entity);
		T& component = m_component_set.emplace_back(std::forward<Args>(args)...);

		if (m_sparse_set.size() <= entity)
		{
			m_sparse_set.resize(static_cast<size_t>(entity) + 1);
		}

		m_sparse_set[entity] = m_component_set.size() - 1;
		return component;
	}

	void* get_raw(Entity entity) override
	{
		size_t index = m_sparse_set.at(entity);
		return &m_component_set[index];
	}

	T& get(Entity entity)
	{
		size_t index = m_sparse_set[entity];
		return m_component_set[index];
	}

	void remove(Entity entity) override
	{
		if (!contains(entity)) return;

		size_t index = m_sparse_set[entity];
		size_t last = m_component_set.size() - 1;

		m_component_set[index] = std::move(m_component_set[last]);
		m_entity_set[index] = m_entity_set[last];

		m_sparse_set[m_entity_set[index]] = index;

		m_component_set.pop_back();
		m_entity_set.pop_back();

		m_sparse_set[entity] = 0;
	}

	bool contains(Entity entity) const override
	{
		if (entity >= m_sparse_set.size()) return false;

		size_t index = m_sparse_set[entity];
		return (index < m_entity_set.size()) && (m_entity_set[index] == entity);
	}

	Entity get_entity(size_t index) const override
	{
		return m_entity_set[index];
	}

private:
	std::vector<T> m_component_set;
	std::vector<Entity> m_entity_set;
	std::vector<size_t> m_sparse_set;
};