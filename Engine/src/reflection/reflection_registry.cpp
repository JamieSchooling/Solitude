#include "reflection/reflection_registry.h"

std::unordered_map<TypeID, TypeReflection>& ReflectionRegistry::get()
{
	static std::unordered_map<TypeID, TypeReflection> types;
	return types;
}

TypeReflection* ReflectionRegistry::get(TypeID type)
{
	return get().contains(type) ? &get().at(type) : nullptr;
}
