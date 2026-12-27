#pragma once

#include "scene/scene.h"

#include <filesystem>
#include <string>

#include "ecs/entity.h"
#include "reflection/reflection.h"

#include "solitude.h"

class SLTD_API SceneSerialiser
{
public:
	SceneSerialiser(Scene& scene) : m_scene(scene) {}

	void serialise_to(std::filesystem::path path);
	void deserialise_from(std::filesystem::path path);

private:
	Scene& m_scene;

	std::string serialise_entity(Entity entity);
	std::string serialise_member(MemberReflection member, void* component_instance);
	void deserialise_entity(std::string_view entity_data);
	void deserialise_member(std::string_view member_data, MemberReflection* member, void* component_instance);
};