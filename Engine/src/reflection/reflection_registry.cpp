#include "reflection/reflection_registry.h"

std::unordered_map<TypeID, TypeReflection>& ReflectionRegistry::get()
{
	static std::unordered_map<TypeID, TypeReflection> types;
	return types;
}