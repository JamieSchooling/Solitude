#pragma once

#include "Reflection/TypeReflection.h"

#include <iostream>
#include <unordered_map>
#include <cstdint>

#include "Solitude.h"

struct SLTD_API ReflectionRegistry
{
	static std::unordered_map<TypeID, TypeReflection>& Get();

	static TypeReflection* Get(TypeID type)
	{
		bool contains = Get().contains(type);
		return contains ? &Get().at(type) : nullptr;
	}
};