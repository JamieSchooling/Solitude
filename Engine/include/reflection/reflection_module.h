#pragma once

#include <unordered_map>

#include "reflection/type_reflection.h"

struct ReflectionModule
{
	std::unordered_map<TypeID, TypeReflection> types;
};

inline ReflectionModule* get_reflection_module()
{
	static ReflectionModule module;
	return &module;
}