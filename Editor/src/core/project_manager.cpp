#include "core/project_manager.h"

#include <imgui_impl_opengl3.h>
#include <imgui_impl_glfw.h>
#include <misc/cpp/imgui_stdlib.h>

#include <rendering/window.h>
#include <core/application.h>
#include <nfd.h>
#include <nfd_glfw3.h>
#include <iostream>
#include <fstream>
#include <zip.h>

#include "build_system/build_system.h"

#include <ctime>

#include <core/logger.h>

void ProjectManager::initialise(const std::filesystem::path& project_path)
{
	if (!project_path.empty())
	{
		ProjectLoadResult result = load_project(project_path);
		switch (result)
		{
		case ProjectLoadResult::Success:
			return;
		case ProjectLoadResult::AlreadyOpen:
			m_show_project_open_modal = true;
			break;
		case ProjectLoadResult::Deleted:
			m_show_project_deleted_modal = true;
			break;
		}
	}

	if (std::filesystem::exists(Application::get_data_path() / "ProjectList.json"))
	{
		std::ifstream stream(Application::get_data_path() / "ProjectList.json");
		std::stringstream sstream;
		sstream << stream.rdbuf();

		JSON data = JSON::parse(sstream.str());

		for (auto& project : data["Projects"])
		{
			std::string p = project.get<std::string>();
			if (std::filesystem::exists(p) && is_project_file(p))
			{
				m_project_list.push_back(get_project_info(p));
			}
		}

		serialise_project_list(); // Removes deleted projects from list file
	}
}

void ProjectManager::update()
{
	ImGui::SetNextWindowPos(ImVec2(0, 0));
	ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);

	ImGuiWindowFlags flags =
		ImGuiWindowFlags_NoDecoration |
		ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoCollapse;

	switch (m_mode)
	{
	case ProjectManagerMode::List:
		draw_project_list(flags);
		break;
	case ProjectManagerMode::Create:
	case ProjectManagerMode::CreateFromPackage:
		draw_project_creator(flags);
		break;
	}

	if (m_show_project_open_modal)
	{
		show_open_project_modal();
	}
	else if (m_show_project_deleted_modal)
	{
		show_project_existance_warn();
	}
}

bool ProjectManager::is_project_file(const std::filesystem::path& file)
{
	return file.extension() == ".solitudeproj" || file.extension() == ".solitudepkg";
}

bool ProjectManager::is_project_loaded() const
{
	return m_is_project_loaded;
}

void ProjectManager::serialise_project_data(/*AssetHandle startup_scene*/)
{
	if (m_current_project_path.empty()) { return; }

	JSON json;
	json["AssetsFolder"] = "Assets";
	//json["StartupScene"] = uuids::to_string(startup_scene);
	time_t timestamp = 0;
	std::time(&timestamp);
	json["LastModified"] = timestamp;

	std::filesystem::path project_file = (m_current_project_path / m_current_project_name).replace_extension(".solitudeproj");
	std::ofstream file(project_file.string());
	if (file.is_open())
	{
		file << json.dump(4); // 4 spaces indentation
		file.close();
	}
	else
	{
		// Handle file opening errors appropriately
		throw std::runtime_error("Unable to open file for writing: " + m_current_project_path.string());
	}
}

void ProjectManager::free_project()
{
	std::filesystem::remove(m_current_project_path / ".lock");
}

void ProjectManager::draw_project_list(ImGuiWindowFlags flags)
{
	ImGui::Begin("Project Manager", nullptr, flags);
	ImGui::PushFont(nullptr, 32.0F);
	ImGui::SetCursorPosX(40);
	ImGui::TextUnformatted("Projects");
	ImGui::PopFont();


	ImGui::BeginChild("Project List", ImVec2(0.0F, ImGui::GetContentRegionAvail().y - 44.0F));
	if (m_project_list.empty())
	{
		ImGui::PushFont(nullptr, 20.0F);
		ImGui::SetCursorPosX(35);
		ImGui::TextUnformatted("No projects yet.");
		ImGui::PopFont();
	}
	else
	{
		for (auto& project : m_project_list)
		{
			ImGui::Separator();
			ProjectLoadResult result = ProjectLoadResult::Unknown;
			if (project_entry(project.name, project.path.string(), project.last_modified_timestamp, ImVec2(ImGui::GetContentRegionAvail().x, 65)))
			{
				result = load_project(project.path);
			}
			ImGui::PushID(project.path.string().c_str());

			switch (result)
			{
			case ProjectLoadResult::AlreadyOpen:
				m_show_project_open_modal = true;
				break;
			case ProjectLoadResult::Deleted:
				m_show_project_deleted_modal = true;
				break;
			}
			ImGui::PopID();
		}
		ImGui::Separator();
	}
	ImGui::EndChild();

	ImGui::SetCursorPosX(ImGui::GetContentRegionAvail().x - 200.0F);
	if (ImGui::Button("Add Project"))
	{
		nfdchar_t* out_path = nullptr;
		nfdopendialogu8args_t args = { nullptr };
		nfdu8filteritem_t filters[1] = { { .name = "Solitude Project", .spec = "solitudeproj,solitudepkg" } };
		args.filterList = filters;
		args.filterCount = 1;
		NFD_GetNativeWindowFromGLFWWindow(Window::get().get_glfw_instance(), &args.parentWindow);
		nfdresult_t result = NFD_OpenDialogU8_With(&out_path, &args);
		if (result == NFD_OKAY)
		{
			ProjectLoadResult load_result = load_project(out_path);
			switch (load_result)
			{
			case ProjectLoadResult::AlreadyOpen:
				m_show_project_open_modal = true;
				break;
			case ProjectLoadResult::Deleted:
				m_show_project_deleted_modal = true;
				break;
			}
			NFD_FreePath(out_path);
		}
	}
	ImGui::SameLine();
	if (ImGui::Button("+ New Project"))
	{
		m_mode = ProjectManagerMode::Create;
	}

	ImGui::End();
}

void ProjectManager::draw_project_creator(ImGuiWindowFlags flags)
{
	ImGui::Begin("Project Creator", nullptr, flags);
	ImGui::PushFont(nullptr, 32.0F);
	ImGui::SetCursorPosX(40);
	ImGui::TextUnformatted(m_mode == ProjectManagerMode::CreateFromPackage ? "Unpackage Project" : "New Project");
	ImGui::PopFont();

	ImGui::SetCursorPosX(40);
	ImGui::TextUnformatted("Project Name");
	ImGui::SetCursorPosX(40);
	if (ImGui::InputText("##Project Name", &m_current_project_name));

	bool project_already_exists = !m_current_project_name.empty() && std::filesystem::exists(m_current_project_path / m_current_project_name);
	if (project_already_exists)
	{
		ImGui::SetCursorPosX(40);
		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.8, 0, 0, 1));
		ImGui::TextUnformatted("A project with this name already exists here.");
		ImGui::PopStyleColor();
	}


	std::string path = (m_current_project_path / m_current_project_name).string();
	ImGui::SetCursorPosX(40);
	ImGui::TextUnformatted("Project Location");
	ImGui::SetCursorPosX(40);
	ImGui::PushStyleColor(ImGuiCol_InputTextCursor, ImVec4(0, 0, 0, 0));
	ImGui::InputText("##Project Path", &path, ImGuiInputTextFlags_ReadOnly | ImGuiInputTextFlags_ElideLeft);
	ImGui::PopStyleColor();
	if (ImGui::IsItemClicked())
	{
		nfdchar_t* out_path = nullptr;
		nfdpickfolderu8args_t args = { 0 };

		NFD_GetNativeWindowFromGLFWWindow(Window::get().get_glfw_instance(), &args.parentWindow);
		nfdresult_t result = NFD_PickFolderU8_With(&out_path, &args);
		if (result == NFD_OKAY)
		{
			m_current_project_path = out_path;

			NFD_FreePath(out_path);
		}
	}

	ImGui::SetCursorPosX(40);
	if (ImGui::Button("Cancel"))
	{
		m_mode = ProjectManagerMode::List;
	}
	ImGui::SameLine();
	ImGui::BeginDisabled(project_already_exists || m_current_project_path.empty() || m_current_project_name.empty());
	if (ImGui::Button("Create") && !m_current_project_path.empty() && !m_current_project_name.empty())
	{
		if (!std::filesystem::exists(m_current_project_path / m_current_project_name))
		{
			switch (m_mode)
			{
			case ProjectManagerMode::Create:
				create_project(m_current_project_path / m_current_project_name);
				break;
			case ProjectManagerMode::CreateFromPackage:
				create_project_from_package(m_current_project_path / m_current_project_name);
				break;
			}
		}
	}
	ImGui::EndDisabled();

	ImGui::End();
}

ProjectLoadResult ProjectManager::load_project(const std::filesystem::path& project_path)
{
	if (project_path.extension() == ".solitudepkg")
	{
		m_current_project_name = project_path.stem().string();
		m_current_project_path = project_path.parent_path();
		m_current_package_source = project_path;
		m_mode = ProjectManagerMode::CreateFromPackage;
		return ProjectLoadResult::Package;
	}
	if (!std::filesystem::exists(project_path))
	{
		return ProjectLoadResult::Deleted;
	}
	if (std::filesystem::exists(project_path.parent_path() / ".lock"))
	{
		return ProjectLoadResult::AlreadyOpen;
	}

	m_current_project_path = project_path.parent_path();

	ProjectInfo project_info = get_project_info(project_path);

	m_current_project_name = project_info.name;
	m_current_project_assets_path = project_info.assets_directory_path;
	m_current_project_library_path = m_current_project_path / "Library";
	//m_startupScene = project_info.startup-scene;

	BuildSystem::configure_project(m_current_project_path);
	BuildSystem::build_project_assembly(m_current_project_path);

	if (!exists_in_project_list(project_path)) m_project_list.push_back(project_info);
	serialise_project_list();
	m_is_project_loaded = true;

	std::ofstream file(project_path.parent_path() / ".lock");
	return ProjectLoadResult::Success;
}

void ProjectManager::show_project_existance_warn()
{
	ImGui::OpenPopup("Project Not Found");

	// Always center this window when appearing
	ImVec2 center = ImGui::GetMainViewport()->GetCenter();
	ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5F, 0.5F));

	if (ImGui::BeginPopupModal("Project Not Found", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
	{
		ImGui::Text("It seems this project no longer exists.");
		ImGui::Separator();

		ImGui::SetItemDefaultFocus();
		ImGui::SetCursorPosX((ImGui::GetContentRegionAvail().x / 2) - 60);
		if (ImGui::Button("OK", ImVec2(120, 0)))
		{
			ImGui::CloseCurrentPopup();
			ImGui::EndPopup();
			m_show_project_deleted_modal = false;
			return;
		}
		ImGui::EndPopup();
	}
}

void ProjectManager::show_open_project_modal()
{
	ImGui::OpenPopup("Project Already Open");

	// Always center this window when appearing
	ImVec2 center = ImGui::GetMainViewport()->GetCenter();
	ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5F, 0.5F));

	if (ImGui::BeginPopupModal("Project Already Open", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
	{
		ImGui::Text("This project is already open in another instance.");
		ImGui::Separator();

		ImGui::SetItemDefaultFocus();
		ImGui::SetCursorPosX((ImGui::GetContentRegionAvail().x / 2) - 60);
		if (ImGui::Button("OK", ImVec2(120, 0)))
		{
			ImGui::CloseCurrentPopup();
			ImGui::EndPopup();
			m_show_project_open_modal = false;
			return;
		}
		ImGui::EndPopup();
	}
}

void ProjectManager::create_project(const std::filesystem::path& project_path)
{
	m_current_project_path = project_path;
	m_current_project_assets_path = project_path / "Assets";
	m_current_project_data_path = project_path / "Data";
	m_current_project_library_path = project_path / "Library";
	std::filesystem::create_directory(m_current_project_path);
	std::filesystem::create_directory(m_current_project_assets_path);
	std::filesystem::create_directory(m_current_project_data_path);
	std::filesystem::create_directory(m_current_project_library_path);

	std::filesystem::path handshake_script = m_current_project_library_path / "handshake.cpp";
	std::filesystem::path sample_script_h = m_current_project_assets_path / "sample_script.h";
	std::filesystem::path sample_script_cpp = m_current_project_assets_path / "sample_script.cpp";
	std::ofstream handshake_script_file(handshake_script);
	if (handshake_script_file.is_open())
	{
		handshake_script_file << m_handshake_script;
		handshake_script_file.close();
	}
	std::ofstream sample_script_h_file(sample_script_h);
	if (sample_script_h_file.is_open())
	{
		sample_script_h_file << m_sample_header_template;
		sample_script_h_file.close();
	}
	std::ofstream sample_script_cpp_file(sample_script_cpp);
	if (sample_script_cpp_file.is_open())
	{
		sample_script_cpp_file << m_sample_script_template;
		sample_script_cpp_file.close();
	}

	std::filesystem::path cmake_list = m_current_project_library_path / "CMakeLists.txt";
	std::ofstream cmake_file(cmake_list);

	std::string cmake_lists_content = m_cmake_template.data();
	std::string_view project_name_placeholder = "[PROJECT_NAME]";
	size_t pos = cmake_lists_content.find(project_name_placeholder);
	cmake_lists_content.replace(pos, project_name_placeholder.size(), m_current_project_name);
	std::string_view project_lib_placeholder = "[PROJECT_LIBRARY_PATH]";
	pos = cmake_lists_content.find(project_lib_placeholder);
	cmake_lists_content.replace(pos, project_lib_placeholder.size(), m_current_project_library_path.generic_string());

	std::string_view project_asset_path_placeholder = "[PROJECT_ASSET_PATH]";
	pos = cmake_lists_content.find(project_asset_path_placeholder);
	while (pos != std::string::npos)
	{
		cmake_lists_content.replace(pos, project_asset_path_placeholder.size(), m_current_project_assets_path.generic_string());

		pos = cmake_lists_content.find(project_asset_path_placeholder);
	}

	std::string_view engine_sdk_path_placeholder = "[ENGINE_SDK_PATH]";
	std::filesystem::path engine_sdk_path = std::filesystem::absolute(Application::get_resource_path()) / "SDK";
	pos = cmake_lists_content.find(engine_sdk_path_placeholder);
	while (pos != std::string::npos)
	{
		cmake_lists_content.replace(pos, engine_sdk_path_placeholder.size(), engine_sdk_path.generic_string());

		pos = cmake_lists_content.find(engine_sdk_path_placeholder);
	}

	if (cmake_file.is_open())
	{
		cmake_file << cmake_lists_content;
		cmake_file.close();
	}
	else
	{
		// Handle file opening errors appropriately
		throw std::runtime_error("Unable to open file for writing: " + cmake_list.string());
	}


	BuildSystem::configure_project(m_current_project_path);
	BuildSystem::build_project_assembly(m_current_project_path);

	JSON json = create_project_json();

	std::filesystem::path project_file = (m_current_project_path / m_current_project_name).replace_extension(".solitudeproj");
	std::ofstream file((m_current_project_path / m_current_project_name).replace_extension(".solitudeproj").string());
	if (file.is_open())
	{
		file << json.dump(4); // 4 spaces indentation
		file.close();
	}
	else
	{
		// Handle file opening errors appropriately
		throw std::runtime_error("Unable to open file for writing: " + m_current_project_path.string());
	}
	ProjectInfo project;
	project.path = project_file;
	m_project_list.push_back(project);
	serialise_project_list();
	m_is_project_loaded = true;
}

void ProjectManager::create_project_from_package(const std::filesystem::path& project_path)
{
	int error = 0;

	zip_t* archive = zip_open(
		m_current_package_source.string().c_str(),
		ZIP_RDONLY,
		&error
	);

	if (!archive)
	{
		return;
	}
	zip_int64_t count = zip_get_num_entries(archive, 0);

	std::filesystem::path project_file;
	for (zip_uint64_t i = 0; i < count; ++i)
	{
		const char* entry_name = zip_get_name(archive, i, 0);
		if (!entry_name)
		{
			continue;
		}

		std::filesystem::path output_path = project_path / entry_name;

		// Directory entry
		if (output_path.filename().empty())
		{
			std::filesystem::create_directories(output_path);
			continue;
		}

		// Ensure parent exists
		std::filesystem::create_directories(output_path.parent_path());

		// Open archive entry
		zip_file_t* file = zip_fopen_index(archive, i, 0);

		if (!file)
		{
			continue;
		}

		// Write file
		std::ofstream out(output_path, std::ios::binary);

		if (!out)
		{
			zip_fclose(file);
			continue;
		}

		char buffer[8192];
		zip_int64_t bytes_read;

		while ((bytes_read = zip_fread(file, buffer, sizeof(buffer))) > 0)
		{
			out.write(buffer, bytes_read);
		}

		zip_fclose(file);

		if (output_path.extension() == ".solitudeproj")
		{
			project_file = output_path;
		}
	}

	zip_discard(archive);

	if (project_file.empty()) { return; }

	load_project(project_file);
}

JSON ProjectManager::create_project_json()
{
	JSON out;
	out["AssetsFolder"] = "Assets";
	time_t timestamp = 0;
	std::time(&timestamp);
	out["LastModified"] = timestamp;
	//out["StartupScene"] = uuids::to_string(AssetHandle());
	return out;
}

ProjectInfo ProjectManager::get_project_info(const std::filesystem::path& project_path)
{
	ProjectInfo project_info;
	std::ifstream stream(project_path);
	std::stringstream sstream;
	sstream << stream.rdbuf();

	JSON data = JSON::parse(sstream.str());

	project_info.name = project_path.stem().string();
	project_info.path = project_path;
	project_info.assets_directory_path = project_path.parent_path() / data["AssetsFolder"].get<std::string>();
	if (data.contains("LastModified"))
	{
		project_info.last_modified_timestamp = data["LastModified"].get<time_t>();
	}
	/*auto handle = AssetHandle::from_string(data["StartupScene"].get<std::string>());
	if (handle.has_value())
	{
		project_info.startup_scene = handle.value();
	}*/
	return project_info;
}

void ProjectManager::serialise_project_list()
{
	JSON json;
	// Prevent duplicates
	std::vector<ProjectInfo> projects_to_serialise(m_project_list);
	m_project_list.clear();
	for (auto& project : projects_to_serialise)
	{
		bool project_not_in_list = !exists_in_project_list(project.path);
		if (std::filesystem::exists(project.path) && project_not_in_list)
		{
			m_project_list.push_back(project);
		}
	}
	for (auto& project : m_project_list)
	{
		json["Projects"].push_back(project.path);
	}
	std::ofstream file(Application::get_data_path() / "ProjectList.json");
	if (file.is_open())
	{
		file << json.dump(4); // 4 spaces indentation
		file.close();
	}
	else
	{
		// Handle file opening errors appropriately
		throw std::runtime_error("Unable to open file for writing: " + (Application::get_data_path() / "ProjectList.json").string());
	}
}

bool ProjectManager::exists_in_project_list(const std::filesystem::path& project_path)
{
	auto it = std::find_if(m_project_list.begin(), m_project_list.end(), [=](ProjectInfo project) { return project.path == project_path; });
	return it != m_project_list.end();
}

bool ProjectManager::project_entry(std::string_view project_name, std::string_view project_path, time_t timestamp, const ImVec2& size)
{
	ImGui::PushID(project_path.data());
	ImGui::SetCursorPosX(30);
	ImGui::BeginChild("ProjectEntry", size, 0, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);

	ImVec2 avail = ImGui::GetContentRegionAvail();

	bool opened = ImGui::Selectable("##select", false, ImGuiSelectableFlags_AllowOverlap, avail);

	ImGui::SetCursorPos(ImVec2(10, 0));

	ImGui::PushFont(nullptr, 20.0F);
	ImGui::AlignTextToFramePadding();
	ImGui::TextUnformatted(project_name.data());
	ImGui::PopFont();

	ImVec2 button_size = ImVec2(50, 50);
	float button_margin_right = 60.0F;
	float prev_cursor_y = ImGui::GetCursorPosY();
	ImGui::SetCursorPos(ImVec2(avail.x - button_margin_right - (button_size.x / 2), (avail.y / 2) - (button_size.y / 2)));
	ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
	ImGui::PushFont(nullptr, 24.0F);
	if (ImGui::Button("X", button_size))
	{
		m_project_list.erase(std::find_if(m_project_list.begin(), m_project_list.end(), [=](ProjectInfo project) { return project.path == project_path; }));
		serialise_project_list();
	}
	ImGui::PopFont();
	ImGui::PopStyleColor();

	ImGui::SetCursorPosY(prev_cursor_y);
	ImGui::SetCursorPosX(10);
	ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(180, 180, 180, 255));
	ImGui::TextUnformatted(project_path.data());
	ImGui::PopStyleColor();

	ImGui::SetCursorPosX(10);
	tm datetime = *localtime(&timestamp);
	char output[50];
	strftime(output, 50, "%b %e, %Y %H:%M", &datetime);
	ImGui::Text("Last Modified: %s", output);

	ImGui::EndChild();

	ImGui::PopID();

	return opened;
}
