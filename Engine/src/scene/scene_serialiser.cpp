#include "scene/scene_serialiser.h"

#include <nlohmann/json.hpp>
#include <fstream>

#include "maths/maths.h"
#include "rendering/colour.h"

using JSON = nlohmann::ordered_json;

void SceneSerialiser::serialise_to(std::filesystem::path path)
{
	JSON out;

	out["Scene"] = m_scene.name;
	std::vector<Entity> entities = m_scene.registry.entities();

	for (auto entity : entities)
	{
		out["Entities"].push_back(JSON::parse(serialise_entity(entity)));
	}

	std::filesystem::path directory = path.parent_path();

	// Check if the directory path is not empty (handles cases where filepath is just a filename)
	if (!directory.empty())
	{
		// Create directories if they don't exist
		if (!std::filesystem::exists(directory))
		{
			if (!std::filesystem::create_directories(directory))
			{
				throw std::runtime_error("Failed to create directories: " + directory.string());
			}
		}
	}

	std::ofstream file(path);
	if (file.is_open())
	{
		file << out.dump(4); // 4 spaces indentation
		file.close();
	}
	else
	{
		// Handle file opening errors appropriately
		throw std::runtime_error("Unable to open file for writing: " + path.string());
	}
}

void SceneSerialiser::deserialise_from(std::filesystem::path path)
{
	m_scene.registry.clear();

	std::ifstream stream(path);
	std::stringstream sstream;
	sstream << stream.rdbuf();

	JSON data = JSON::parse(sstream.str());
	if (!data.contains("Scene")) return;
	if (!data.contains("Entities")) return;

	m_scene.name = data["Scene"];
	if (m_scene.name != path.stem())
	{
		m_scene.name = path.stem().string();
	}
	for (auto& entity : data["Entities"])
	{
		deserialise_entity(entity.dump());
	}
}

std::string SceneSerialiser::serialise_entity(Entity entity)
{
	JSON out;
	std::string name = "Unnamed Entity";

	auto components = m_scene.registry.all_components_on(entity);

	for (auto [type, component] : components)
	{
		TypeReflection* reflection = ReflectionRegistry::get(type);
		if (!reflection) { continue; }
		auto members = reflection->members;
		out[reflection->name]["Type"] = reflection->type;
		for (auto member : members)
		{
			out[reflection->name]["Members"].push_back(JSON::parse(serialise_member(member, component)));
		}
	}

    return out.dump();
}

std::string SceneSerialiser::serialise_member(MemberReflection member, void* component_instance)
{
	JSON out;
	out["Name"] = member.name;
	out["Type"] = member.type;
    if (member.type == get_type_id<bool>())
	{
		bool value = member.get<bool>(component_instance);
		out["Value"] = value;
	}	
	else if (member.type == get_type_id<int>())
	{
		int value = member.get<int>(component_instance);
		out["Value"] = value;
	}
	else if (member.type == get_type_id<float>())
	{
		float value = member.get<float>(component_instance);
		out["Value"] = value;
	}
	else if (member.type == get_type_id<Vector2>())
	{
		Vector2 value = member.get<Vector2>(component_instance);
		out["Value"] = { value.x, value.y };
	}
	else if (member.type == get_type_id<Vector3>())
	{
		Vector3 value = member.get<Vector3>(component_instance);
		out["Value"] = { value.x, value.y, value.z };
	}
	else if (member.type == get_type_id<Vector4>())
	{
		Vector4 value = member.get<Vector4>(component_instance);
		out["Value"] = { value.x, value.y, value.z, value.w };
	}
	else if (member.type == get_type_id<Quaternion>())
	{
		Quaternion value = member.get<Quaternion>(component_instance);
		out["Value"] = { value.x, value.y, value.z, value.w };
	}
	else if (member.type == get_type_id<std::string>())
	{
		std::string value = member.get<std::string>(component_instance);
		out["Value"] = value;
	}
	else if (member.type == get_type_id<Colour>())
	{
		Colour colour = member.get<Colour>(component_instance);
		Vector4 value = colour.colour;
		out["Value"] = { value.x, value.y, value.z, value.w };
	}
	return out.dump();
}

void SceneSerialiser::deserialise_entity(std::string_view entity_data)
{
	JSON data = JSON::parse(entity_data);
	Entity entity = m_scene.registry.create();
	for (auto& [name, comp_data] : data.items())
	{
		TypeID type = comp_data["Type"].get<TypeID>();
		void* component = m_scene.registry.emplace(type, entity);
		if (!component) { continue; }
		
		for (auto& member_data : comp_data["Members"])
		{
			auto member = ReflectionRegistry::get(type)->find(member_data["Name"].get<std::string_view>());
			deserialise_member(member_data.dump(), member, component);
		}
	}
}

void SceneSerialiser::deserialise_member(std::string_view member_data, MemberReflection* member, void* component_instance)
{
	JSON data = JSON::parse(member_data);

	if (data["Type"] == get_type_id<bool>())
	{
		bool value = data["Value"].get<bool>();
		member->set(component_instance, value);
	}
	else if (data["Type"] == get_type_id<int>())
	{
		int value = data["Value"].get<int>();
		member->set(component_instance, value);
	}
	else if (data["Type"] == get_type_id<float>())
	{
		float value = data["Value"].get<float>();
		member->set(component_instance, value);
	}
	else if (data["Type"] == get_type_id<Vector2>())
	{
		auto value = data["Value"];
		Vector2 vec = Vector2(value[0].get<float>(), value[1].get<float>());
		member->set(component_instance, vec);
	}
	else if (data["Type"] == get_type_id<Vector3>())
	{
		auto value = data["Value"];
		Vector3 vec = Vector3(value[0].get<float>(), value[1].get<float>(), value[2].get<float>());
		member->set(component_instance, vec);
	}
	else if (data["Type"] == get_type_id<Vector4>())
	{
		auto value = data["Value"];
		Vector4 vec = Vector4(value[0].get<float>(), value[1].get<float>(), value[2].get<float>(), value[3].get<float>());
		member->set(component_instance, vec);
	}
	else if (data["Type"] == get_type_id<Quaternion>())
	{
		auto value = data["Value"];
		Quaternion quat = Quaternion(value[3].get<float>(), value[0].get<float>(), value[1].get<float>(), value[2].get<float>());
		member->set(component_instance, quat);
	}
	else if (data["Type"] == get_type_id<std::string>())
	{
		std::string value = data["Value"].get<std::string>();
		member->set(component_instance, value);
	}
	else if (data["Type"] == get_type_id<Colour>())
	{
		auto value = data["Value"];
		Colour colour = Vector4(value[0].get<float>(), value[1].get<float>(), value[2].get<float>(), value[3].get<float>());
		member->set(component_instance, colour);
	}
}
