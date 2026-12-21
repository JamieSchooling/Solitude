#pragma once

#include <unordered_map>

#include "Reflection/TypeReflection.h"

struct ReflectionModule
{
	std::unordered_map<TypeID, TypeReflection> Types;
};

inline ReflectionModule* GetReflectionModule()
{
	static ReflectionModule module;
	return &module;
}