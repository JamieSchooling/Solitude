#pragma once

#include "Reflection/ReflectionModule.h"
#include "Reflection/ReflectionRegistry.h"
#include "Reflection/PropertyAttributes.h"
#include "Reflection/TypeID.h"

#include "Core/Logger.h"

template <typename T>
struct RegisterRuntimeReflection
{
	RegisterRuntimeReflection()
	{
		GetReflectionModule()->Types[GetTypeID<T>()] = GenerateTypeReflection<T>();
	}
};

#define RUNTIME_REFLECT(Type) RegisterRuntimeReflection<Type> _reg_##Type;