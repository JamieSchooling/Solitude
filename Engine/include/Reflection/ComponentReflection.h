#pragma once

#include <vector>
#include <unordered_map>

#include "Reflection/Property.h"
#include "Reflection/TypeID.h"

struct IComponentReflection
{
	virtual ~IComponentReflection() = default;
	virtual const char* Name() const = 0;
	virtual IProperty* GetProperty(const char* m_name) const = 0;
	virtual const std::vector<IProperty*>& GetProperties() const = 0;
	virtual const char* TryGetHeader(size_t index) const = 0;
	virtual bool IsOnEntity(Registry& r, Entity e) const = 0;
	virtual void Emplace(Registry& r, Entity e) const = 0;
	virtual void Erase(Registry& r, Entity e) const = 0;
	virtual void Initialise(Registry& r, Entity e) const = 0;
	virtual TypeID GetTypeID() = 0;

	template<typename T>
	T* GetTarget(Registry& r, Entity e) const
	{
		if (!IsOnEntity(r, e))
			return nullptr;

		if constexpr (std::is_empty_v<T>)
		{
			return nullptr;
		}
		else
		{
			return &r.Get<T>(e);
		}
	}
};

template<typename T>
struct ComponentReflection : IComponentReflection
{
	ComponentReflection(const char* m_name, std::vector<IProperty*> properties, std::unordered_map<size_t, const char*> headers)
		: m_name(m_name), m_typeID(Hash(m_name)), m_properties(properties), m_headers(headers)
	{
	}

	const char* Name() const override
	{
		return m_name;
	}

	IProperty* GetProperty(const char* m_name) const override
	{
		auto it = std::find_if(m_properties.begin(), m_properties.end(), [&](IProperty* p) { return std::string(p->Name()) == std::string(m_name); });
		return it != m_properties.end() ? *it : nullptr;
	}

	const std::vector<IProperty*>& GetProperties() const override
	{
		return m_properties;
	}

	const char* TryGetHeader(size_t index) const override
	{
		if (m_headers.contains(index))
		{
			return m_headers.at(index);
		}

		return nullptr;
	}

	bool IsOnEntity(Registry& r, Entity e) const override
	{
		return r.Has<T>(e);
	}

	void Emplace(Registry& r, Entity e) const override
	{
		if (!r.Has<T>(e)) { r.Emplace<T>(e); }
	}

	void Erase(Registry& r, Entity e) const override
	{
		if (r.Has<T>(e)) { r.Remove<T>(e); }
	}

	void Initialise(Registry& r, Entity e) const override
	{
		T* component = GetTarget<T>(r, e);
		if constexpr (requires { component->Initialise(); })
		{
			component->Initialise();
		}
	}

	TypeID GetTypeID()
	{
		return m_typeID;
	}
private:
	const char* m_name;
	TypeID m_typeID;
	std::vector<IProperty*> m_properties;
	std::unordered_map<size_t, const char*> m_headers;
};