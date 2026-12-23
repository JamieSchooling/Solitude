#include "Reflection/ReflectionRegistry.h"

std::unordered_map<TypeID, TypeReflection>& ReflectionRegistry::Get()
{
	static std::unordered_map<TypeID, TypeReflection> types;
	return types;
}