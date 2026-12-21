#pragma once

#include "Reflection/TypeReflection.h"

#include <iostream>
#include <unordered_map>
#include <cstdint>

struct ReflectionRegistry
{
	static std::unordered_map<TypeID, TypeReflection>& Get()
	{
		static std::unordered_map<TypeID, TypeReflection> types;
		return types;
	}

	static TypeReflection* Get(TypeID type)
	{
		return Get().contains(type) ? &Get().at(type) : nullptr;
	}
};