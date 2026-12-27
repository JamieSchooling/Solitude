#pragma once

#include "solitude.h"

#include "ecs/component_storage.h"
#include "reflection/type_id.h"

#include <memory>
#include <unordered_map>

using StorageFactory = std::unique_ptr<IComponentStorage> (*)();

struct ModuleECSRegistry
{
	std::unordered_map<TypeID, StorageFactory> storage_factories;
};

inline ModuleECSRegistry* get_module_ecs_registry()
{
	static ModuleECSRegistry module;
	return &module;
}

struct SLTD_API ComponentRegistry
{
	static std::unordered_map<TypeID, StorageFactory>& get();

	static StorageFactory get(TypeID type);
};