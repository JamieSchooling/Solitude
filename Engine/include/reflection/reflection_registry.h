#pragma once

#include "reflection/type_reflection.h"

#include <iostream>
#include <unordered_map>
#include <cstdint>

#include "solitude.h"

struct SLTD_API ReflectionRegistry
{
	static std::unordered_map<TypeID, TypeReflection>& get();

	static TypeReflection* get(TypeID type)
	{
		return get().contains(type) ? &get().at(type) : nullptr;
	}
};