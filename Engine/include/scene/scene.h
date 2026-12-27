#pragma once

#include "ecs/registry.h"

#include <string>

struct Scene
{
	std::string name = "Scene";
	Registry registry;
};