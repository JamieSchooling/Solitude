#pragma once

#include <meta>
#include <ranges>
#include <string>
#include <vector>

#include "Core/Logger.h"
#include "Reflection/TypeID.h"

struct MemberReflection
{
	TypeID Type;
	std::string_view Name;

	void* (*GetRaw) (void* instance);
	void (*SetRaw) (void* instance, const void* value);

	template <typename T>
	T& Get(void* instance)
	{
		return *static_cast<T*>(GetRaw(instance));
	}

	template <typename T>
	void Set(void* instance, const T& value)
	{
		SetRaw(instance, &value);
	}
};

struct TypeReflection
{
	TypeID Type;
	std::string_view Name;
	std::string_view Identifier;

	std::vector<MemberReflection> Members;

	MemberReflection* Find(std::string_view name)
	{
		auto it = std::ranges::find(Members, name, &MemberReflection::Name);

		return it != Members.end() ? &*it : nullptr;
	}
};

template <typename T>
TypeReflection GenerateTypeReflection()
{
	TypeReflection type;
	type.Type = GetTypeID<T>();
	type.Name = std::meta::display_string_of(^^T);
	type.Identifier = std::meta::identifier_of(^^T);

    template for (constexpr auto field : std::define_static_array(std::meta::nonstatic_data_members_of(^^T, std::meta::access_context::unchecked())))
	{
		using MemberType = [:std::meta::type_of(field):];

		if constexpr (!std::meta::is_bit_field(field) && !std::is_const_v<MemberType> && !std::is_volatile_v<MemberType>)
        {
            type.Members.push_back({
				.Type = GetTypeID<MemberType>(),
                .Name = std::meta::identifier_of(field),

                .GetRaw = [](void* instance) -> void*
                {
                    T& object = *static_cast<T*>(instance);
                    return std::addressof(object.[:field:]);
                },

                .SetRaw = [](void* instance, const void* value)
                {
                    T& object = *static_cast<T*>(instance);

                    object.[:field:] = *static_cast<const MemberType*>(value);
                }
            });
        }
	}

	return type;
}