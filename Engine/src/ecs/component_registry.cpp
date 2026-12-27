#include "ecs/component_registry.h"

std::unordered_map<TypeID, StorageFactory>& ComponentRegistry::get()
{
	static std::unordered_map<TypeID, StorageFactory> storage_factories;
	return storage_factories;
}

StorageFactory ComponentRegistry::get(TypeID type)
{
	return get().contains(type) ? get().at(type) : nullptr;
}
