#pragma once

#include "ecs/registry.h"
#include "ecs/component_storage.h"
#include "ecs/component_registry.h"
#include "ecs/entity.h"
#include "reflection/reflection.h"

template <typename T>
struct RegisterComponent
{
	RegisterComponent()
	{
		get_module_ecs_registry()->storage_factories[get_type_id<T>()] = 
		[]() -> std::unique_ptr<IComponentStorage> 
		{ 
			auto storage = std::make_unique<ComponentStorage<T>>();
			return std::move(storage);
		};
	}
};

#define COMPONENT(type) \
	RUNTIME_REFLECT(type) \
	static const RegisterComponent<type> comp_##type;