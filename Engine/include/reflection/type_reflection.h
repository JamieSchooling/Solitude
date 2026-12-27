#pragma once

#include <meta>
#include <ranges>
#include <string>
#include <vector>

#include "Core/Logger.h"
#include "reflection/type_id.h"

struct MemberReflection
{
	TypeID type;
	std::string_view name;

	void* (*get_raw) (void* instance);
	void (*set_raw) (void* instance, const void* value);

	template <typename T>
	T& get(void* instance)
	{
		return *static_cast<T*>(get_raw(instance));
	}

	template <typename T>
	void set(void* instance, const T& value)
	{
		set_raw(instance, &value);
	}
};

using TypeFactory = void*(*)();

struct TypeReflection
{
	TypeID type;
	std::string_view name;
	std::string_view identifier;
	TypeFactory factory = nullptr;

	std::vector<MemberReflection> members;

	MemberReflection* find(std::string_view name)
	{
		auto it = std::ranges::find(members, name, &MemberReflection::name);

		return it != members.end() ? &*it : nullptr;
	}
};

template <typename T>
TypeReflection generate_type_metadata()
{
	TypeReflection type;
	type.type = get_type_id<T>();
	type.name = std::meta::display_string_of(^^T);
	type.identifier = std::meta::identifier_of(^^T);

	if constexpr (std::meta::is_default_constructible_type(^^T))
	{
		type.factory = []() -> void* { return new T(); };
	}

    template for (constexpr auto field : std::define_static_array(std::meta::nonstatic_data_members_of(^^T, std::meta::access_context::unchecked())))
	{
		using MemberType = [:std::meta::type_of(field):];

		if constexpr (!std::meta::is_bit_field(field) && !std::is_const_v<MemberType> && !std::is_volatile_v<MemberType>)
        {
            type.members.push_back({
				.type = get_type_id<MemberType>(),
                .name = std::meta::identifier_of(field),

                .get_raw = [](void* instance) -> void*
                {
                    T& object = *static_cast<T*>(instance);
                    return std::addressof(object.[:field:]);
                },

                .set_raw = [](void* instance, const void* value)
                {
                    T& object = *static_cast<T*>(instance);

                    object.[:field:] = *static_cast<const MemberType*>(value);
                }
            });
        }
	}

	return type;
}