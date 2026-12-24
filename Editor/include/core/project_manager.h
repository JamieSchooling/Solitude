#pragma once

#include <filesystem>

#include <imgui.h>

#include <nlohmann/json.hpp>

//#include <assets/asset_handle.h>

using JSON = nlohmann::ordered_json;

enum class ProjectManagerMode
{
	List,
	Create,
	CreateFromPackage,
};

enum class ProjectLoadResult
{
	Unknown,
	Success,
	AlreadyOpen,
	Deleted,
	Package,
};

struct ProjectInfo
{
	std::string name;
	std::filesystem::path path;
	std::filesystem::path assets_directory_path;
	time_t last_modified_timestamp;
	//AssetHandle startup_scene;
};

class ProjectManager
{
public:
	void initialise(const std::filesystem::path& project_path);
	void update();

	static bool is_project_file(const std::filesystem::path& file);
	bool is_project_loaded() const;
	std::filesystem::path get_project_path() { return m_current_project_path; }
	std::filesystem::path get_project_assets_path() { return m_current_project_assets_path; }
	std::filesystem::path get_project_data_path() { return m_current_project_data_path; }
	std::filesystem::path get_project_library_path() { return m_current_project_library_path; }
	//AssetHandle get_startup_scene() { return m_startup_scene; }

	void serialise_project_data(/*AssetHandle startup_scene*/);
	void free_project();
private:
	bool m_is_project_loaded = false;
	ProjectManagerMode m_mode = ProjectManagerMode::List;
	std::string m_current_project_name = "Untitled";
	std::filesystem::path m_current_project_path;
	std::filesystem::path m_current_project_assets_path;
	std::filesystem::path m_current_project_data_path;
	std::filesystem::path m_current_project_library_path;
	//AssetHandle m_startupScene;
	bool m_show_project_open_modal = false;
	bool m_show_project_deleted_modal = false;

	std::filesystem::path m_current_package_source;

	std::vector<ProjectInfo> m_project_list;

	void draw_project_list(ImGuiWindowFlags flags);
	void draw_project_creator(ImGuiWindowFlags flags);

	ProjectLoadResult load_project(const std::filesystem::path& project_path);
	void show_project_existance_warn();
	void show_open_project_modal();

	void create_project(const std::filesystem::path& project_path);
	void create_project_from_package(const std::filesystem::path& project_path);
	JSON create_project_json();
	ProjectInfo get_project_info(const std::filesystem::path& project_path);
	void serialise_project_list();
	bool exists_in_project_list(const std::filesystem::path& project_path);

	bool project_entry(std::string_view project_name, std::string_view project_path, time_t timestamp, const ImVec2& size);


	std::string_view m_cmake_template = R"CMAKE(
	cmake_minimum_required(VERSION 4.4)
	project ([PROJECT_NAME])

	set(GAME GameAssembly)

	add_library(${GAME} SHARED)

	file(GLOB_RECURSE sources CONFIGURE_DEPENDS "[PROJECT_ASSET_PATH]/*.cpp" "[PROJECT_ASSET_PATH]/*.h")
	target_sources(${GAME} PRIVATE handshake.cpp ${sources})
	
	set_target_properties(${GAME} PROPERTIES
		CXX_STANDARD 26
		RUNTIME_OUTPUT_DIRECTORY "[PROJECT_LIBRARY_PATH]/$<0:>"
	)
	target_compile_options(${GAME} PRIVATE -freflection)

	set(CMAKE_PREFIX_PATH "[ENGINE_SDK_PATH]")

	find_package(Engine REQUIRED)

	target_link_libraries(${GAME} PRIVATE Solitude::Engine)
	
	)CMAKE";

	std::string_view m_handshake_script = R"SCRIPT(
	#include <reflection/reflection.h>

	#include <core/logger.h>
	
	extern "C" __declspec(dllexport)
	ReflectionModule* handshake()
	{
		return get_reflection_module();
	}
	)SCRIPT";

	std::string_view m_sample_header_template = R"SCRIPT(
	#pragma once

	#include <reflection/reflection.h>

	struct SampleComponent {};
	RUNTIME_REFLECT(SampleComponent);

	)SCRIPT";

	std::string_view m_sample_script_template = R"SCRIPT(
	#include "sample_script.h"

	)SCRIPT";
};