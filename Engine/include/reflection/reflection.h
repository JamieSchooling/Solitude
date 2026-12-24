#pragma once

#include "reflection/reflection_module.h"
#include "reflection/reflection_registry.h"
#include "reflection/property_attributes.h"
#include "reflection/type_id.h"

#include "core/logger.h"

template <typename T>
struct RegisterRuntimeReflection
{
	RegisterRuntimeReflection()
	{
		get_reflection_module()->types[get_type_id<T>()] = generate_type_metadata<T>();
	}
};

#define RUNTIME_REFLECT(type) static const RegisterRuntimeReflection<type> reg_##type;