#include "Core/ProjectManager.h"

#include <imgui_impl_opengl3.h>
#include <imgui_impl_glfw.h>
#include <misc/cpp/imgui_stdlib.h>

#include <Rendering/Window.h>
#include <Core/Application.h>
#include <nfd.h>
#include <nfd_glfw3.h>
#include <iostream>
#include <fstream>
#include <zip.h>

#include "Build-System/BuildSystem.h"

#include <ctime>

#include <Core/Logger.h>

void ProjectManager::Initialise(std::filesystem::path projectPath)
{
	if (!projectPath.empty())
	{
		ProjectLoadResult result = LoadProject(projectPath);
		switch (result)
		{
		case ProjectLoadResult::Success:
			return;
		case ProjectLoadResult::AlreadyOpen:
			m_showProjectOpenModal = true;
			break;
		case ProjectLoadResult::Deleted:
			m_showProjectDeletedModal = true;
			break;
		}
	}

	if (std::filesystem::exists(Application::GetDataPath() / "ProjectList.json"))
	{
		std::ifstream stream(Application::GetDataPath() / "ProjectList.json");
		std::stringstream sstream;
		sstream << stream.rdbuf();

		JSON data = JSON::parse(sstream.str());

		for (auto& project : data["Projects"])
		{
			std::string p = project.get<std::string>();
			if (std::filesystem::exists(p) && IsProjectFile(p))
			{
				m_projectList.push_back(GetProjectInfo(p));
			}
		}

		SerialiseProjectList(); // Removes deleted projects from list file
	}
}

void ProjectManager::Update()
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
		DrawProjectList(flags);
		break;
	case ProjectManagerMode::Create:
	case ProjectManagerMode::CreateFromPackage:
		DrawProjectCreator(flags);
		break;
	}

	if (m_showProjectOpenModal)
	{
		ShowProjectOpenModal();
	}
	else if (m_showProjectDeletedModal)
	{
		ShowProjectExistanceWarn();
	}
}

bool ProjectManager::IsProjectFile(std::filesystem::path file)
{
	return file.extension() == ".solitudeproj" || file.extension() == ".solitudepkg";
}

bool ProjectManager::IsProjectLoaded()
{
	return m_isProjectLoaded;
}

void ProjectManager::SerialiseProjectData(/*AssetHandle startupScene*/)
{
	if (m_currentProjectPath.empty()) { return; }

	JSON json;
	json["AssetsFolder"] = "Assets";
	//json["StartupScene"] = uuids::to_string(startupScene);
	time_t timestamp;
	std::time(&timestamp);
	json["LastModified"] = timestamp;

	std::filesystem::path projectFile = (m_currentProjectPath / m_currentProjectName).replace_extension(".solitudeproj");
	std::ofstream file((m_currentProjectPath / m_currentProjectName).replace_extension(".solitudeproj").string());
	if (file.is_open())
	{
		file << json.dump(4); // 4 spaces indentation
		file.close();
	}
	else
	{
		// Handle file opening errors appropriately
		throw std::runtime_error("Unable to open file for writing: " + m_currentProjectPath.string());
	}
}

void ProjectManager::FreeProject()
{
	std::filesystem::remove(m_currentProjectPath / ".lock");
}

void ProjectManager::DrawProjectList(ImGuiWindowFlags flags)
{
	ImGui::Begin("Project Manager", nullptr, flags);
	ImGui::PushFont(nullptr, 32.0f);
	ImGui::SetCursorPosX(40);
	ImGui::TextUnformatted("Projects");
	ImGui::PopFont();


	ImGui::BeginChild("Project List", ImVec2(0.0f, ImGui::GetContentRegionAvail().y - 44.0f));
	if (m_projectList.empty())
	{
		ImGui::PushFont(nullptr, 20.0f);
		ImGui::SetCursorPosX(35);
		ImGui::TextUnformatted("No projects yet.");
		ImGui::PopFont();
	}
	else
	{
		for (auto& project : m_projectList)
		{
			ImGui::Separator();
			static bool showLoadFailed = false;
			ProjectLoadResult result = ProjectLoadResult::Unknown;
			if (ProjectEntry(project.Name, project.Path.string(), project.LastModifiedTimestamp, ImVec2(ImGui::GetContentRegionAvail().x, 65)))
			{
				result = LoadProject(project.Path);
			}
			ImGui::PushID(project.Path.string().c_str());

			switch (result)
			{
			case ProjectLoadResult::AlreadyOpen:
				m_showProjectOpenModal = true;
				break;
			case ProjectLoadResult::Deleted:
				m_showProjectDeletedModal = true;
				break;
			}
			ImGui::PopID();
		}
		ImGui::Separator();
	}
	ImGui::EndChild();

	ImGui::SetCursorPosX(ImGui::GetContentRegionAvail().x - 200.0f);
	if (ImGui::Button("Add Project"))
	{
		nfdchar_t* outPath = nullptr;
		nfdopendialogu8args_t args = { 0 };
		nfdu8filteritem_t filters[1] = { { "Solitude Project", "solitudeproj,solitudepkg" } };
		args.filterList = filters;
		args.filterCount = 1;
		NFD_GetNativeWindowFromGLFWWindow(Window::Get().GetGLFWInstance(), &args.parentWindow);
		nfdresult_t result = NFD_OpenDialogU8_With(&outPath, &args);
		if (result == NFD_OKAY)
		{
			ProjectLoadResult loadRes = LoadProject(outPath);
			switch (loadRes)
			{
			case ProjectLoadResult::AlreadyOpen:
				m_showProjectOpenModal = true;
				break;
			case ProjectLoadResult::Deleted:
				m_showProjectDeletedModal = true;
				break;
			}
			NFD_FreePath(outPath);
		}
	}
	ImGui::SameLine();
	if (ImGui::Button("+ New Project"))
	{
		m_mode = ProjectManagerMode::Create;
	}

	ImGui::End();
}

void ProjectManager::DrawProjectCreator(ImGuiWindowFlags flags)
{
	ImGui::Begin("Project Creator", nullptr, flags);
	ImGui::PushFont(nullptr, 32.0f);
	ImGui::SetCursorPosX(40);
	ImGui::TextUnformatted(m_mode == ProjectManagerMode::CreateFromPackage ? "Unpackage Project" : "New Project");
	ImGui::PopFont();

	ImGui::SetCursorPosX(40);
	ImGui::TextUnformatted("Project Name");
	ImGui::SetCursorPosX(40);
	if (ImGui::InputText("##Project Name", &m_currentProjectName));

	bool projectAlreadyExists = !m_currentProjectName.empty() && std::filesystem::exists(m_currentProjectPath / m_currentProjectName);
	if (projectAlreadyExists)
	{
		ImGui::SetCursorPosX(40);
		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.8, 0, 0, 1));
		ImGui::TextUnformatted("A project with this name already exists here.");
		ImGui::PopStyleColor();
	}


	std::string path = (m_currentProjectPath / m_currentProjectName).string();
	ImGui::SetCursorPosX(40);
	ImGui::TextUnformatted("Project Location");
	ImGui::SetCursorPosX(40);
	ImGui::PushStyleColor(ImGuiCol_InputTextCursor, ImVec4(0, 0, 0, 0));
	ImGui::InputText("##Project Path", &path, ImGuiInputTextFlags_ReadOnly | ImGuiInputTextFlags_ElideLeft);
	ImGui::PopStyleColor();
	if (ImGui::IsItemClicked())
	{
		nfdchar_t* outPath = nullptr;
		nfdpickfolderu8args_t args = { 0 };

		NFD_GetNativeWindowFromGLFWWindow(Window::Get().GetGLFWInstance(), &args.parentWindow);
		nfdresult_t result = NFD_PickFolderU8_With(&outPath, &args);
		if (result == NFD_OKAY)
		{
			m_currentProjectPath = outPath;

			NFD_FreePath(outPath);
		}
	}

	ImGui::SetCursorPosX(40);
	if (ImGui::Button("Cancel"))
	{
		m_mode = ProjectManagerMode::List;
	}
	ImGui::SameLine();
	ImGui::BeginDisabled(projectAlreadyExists || m_currentProjectPath.empty() || m_currentProjectName.empty());
	if (ImGui::Button("Create") && !m_currentProjectPath.empty() && !m_currentProjectName.empty())
	{
		if (!std::filesystem::exists(m_currentProjectPath / m_currentProjectName))
		{
			switch (m_mode)
			{
			case ProjectManagerMode::Create:
				CreateProject(m_currentProjectPath / m_currentProjectName);
				break;
			case ProjectManagerMode::CreateFromPackage:
				CreateProjectFromPackage(m_currentProjectPath / m_currentProjectName);
				break;
			}
		}
	}
	ImGui::EndDisabled();

	ImGui::End();
}

ProjectLoadResult ProjectManager::LoadProject(std::filesystem::path projectPath)
{
	if (projectPath.extension() == ".solitudepkg")
	{
		m_currentProjectName = projectPath.stem().string();
		m_currentProjectPath = projectPath.parent_path();
		m_currentPackageSource = projectPath;
		m_mode = ProjectManagerMode::CreateFromPackage;
		return ProjectLoadResult::Package;
	}
	if (!std::filesystem::exists(projectPath))
	{
		return ProjectLoadResult::Deleted;
	}
	if (std::filesystem::exists(projectPath.parent_path() / ".lock"))
	{
		return ProjectLoadResult::AlreadyOpen;
	}

	m_currentProjectPath = projectPath.parent_path();

	ProjectInfo projectInfo = GetProjectInfo(projectPath);

	m_currentProjectName = projectInfo.Name;
	m_currentProjectAssetsPath = projectInfo.AssetsDirectoryPath;
	m_currentProjectLibraryPath = m_currentProjectPath / "Library";
	//m_startupScene = projectInfo.StartupScene;

	BuildSystem::ConfigureProject(m_currentProjectPath);
	BuildSystem::BuildProjectAssembly(m_currentProjectPath);

	if (!ExistsInProjectList(projectPath)) m_projectList.push_back(projectInfo);
	SerialiseProjectList();
	m_isProjectLoaded = true;

	std::ofstream file(projectPath.parent_path() / ".lock");
	return ProjectLoadResult::Success;
}

void ProjectManager::ShowProjectExistanceWarn()
{
	ImGui::OpenPopup("Project Not Found");

	// Always center this window when appearing
	ImVec2 center = ImGui::GetMainViewport()->GetCenter();
	ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));

	if (ImGui::BeginPopupModal("Project Not Found", NULL, ImGuiWindowFlags_AlwaysAutoResize))
	{
		ImGui::Text("It seems this project no longer exists.");
		ImGui::Separator();

		ImGui::SetItemDefaultFocus();
		ImGui::SetCursorPosX((ImGui::GetContentRegionAvail().x / 2) - 60);
		if (ImGui::Button("OK", ImVec2(120, 0)))
		{
			ImGui::CloseCurrentPopup();
			ImGui::EndPopup();
			m_showProjectDeletedModal = false;
			return;
		}
		ImGui::EndPopup();
	}
}

void ProjectManager::ShowProjectOpenModal()
{
	ImGui::OpenPopup("Project Already Open");

	// Always center this window when appearing
	ImVec2 center = ImGui::GetMainViewport()->GetCenter();
	ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));

	if (ImGui::BeginPopupModal("Project Already Open", NULL, ImGuiWindowFlags_AlwaysAutoResize))
	{
		ImGui::Text("This project is already open in another instance.");
		ImGui::Separator();

		ImGui::SetItemDefaultFocus();
		ImGui::SetCursorPosX((ImGui::GetContentRegionAvail().x / 2) - 60);
		if (ImGui::Button("OK", ImVec2(120, 0)))
		{
			ImGui::CloseCurrentPopup();
			ImGui::EndPopup();
			m_showProjectOpenModal = false;
			return;
		}
		ImGui::EndPopup();
	}
}

void ProjectManager::CreateProject(std::filesystem::path projectPath)
{
	m_currentProjectPath = projectPath;
	m_currentProjectAssetsPath = projectPath / "Assets";
	m_currentProjectDataPath = projectPath / "Data";
	m_currentProjectLibraryPath = projectPath / "Library";
	std::filesystem::create_directory(m_currentProjectPath);
	std::filesystem::create_directory(m_currentProjectAssetsPath);
	std::filesystem::create_directory(m_currentProjectDataPath);
	std::filesystem::create_directory(m_currentProjectLibraryPath);

	std::filesystem::path handshakeScript = m_currentProjectLibraryPath / "Handshake.cpp";
	std::filesystem::path sampleScriptH = m_currentProjectAssetsPath / "SampleScript.h";
	std::filesystem::path sampleScriptCpp = m_currentProjectAssetsPath / "SampleScript.cpp";
	std::ofstream handshakeScriptFile(handshakeScript);
	if (handshakeScriptFile.is_open())
	{
		handshakeScriptFile << m_handshakeScript;
		handshakeScriptFile.close();
	}
	std::ofstream sampleScriptHFile(sampleScriptH);
	if (sampleScriptHFile.is_open())
	{
		sampleScriptHFile << m_sampleHeaderTemplate;
		sampleScriptHFile.close();
	}
	std::ofstream sampleScriptCppFile(sampleScriptCpp);
	if (sampleScriptCppFile.is_open())
	{
		sampleScriptCppFile << m_sampleScriptTemplate;
		sampleScriptCppFile.close();
	}

	std::filesystem::path cmakeList = m_currentProjectLibraryPath / "CMakeLists.txt";
	std::ofstream cmakeFile(cmakeList);

	std::string cmakeListsContent = m_cmakeTemplate;
	std::string projectNamePlaceholder = "[PROJECT_NAME]";
	size_t pos = cmakeListsContent.find(projectNamePlaceholder);
	cmakeListsContent.replace(pos, projectNamePlaceholder.size(), m_currentProjectName);
	std::string projectLibPlaceholder = "[PROJECT_LIBRARY_PATH]";
	pos = cmakeListsContent.find(projectLibPlaceholder);
	cmakeListsContent.replace(pos, projectLibPlaceholder.size(), m_currentProjectLibraryPath.generic_string());

	std::string projectAssetPathPlaceholder = "[PROJECT_ASSET_PATH]";
	pos = cmakeListsContent.find(projectAssetPathPlaceholder);
	while (pos != std::string::npos)
	{
		cmakeListsContent.replace(pos, projectAssetPathPlaceholder.size(), m_currentProjectAssetsPath.generic_string());

		pos = cmakeListsContent.find(projectAssetPathPlaceholder);
	}

	std::string engineSDKPathPlaceholder = "[ENGINE_SDK_PATH]";
	std::filesystem::path engineSDKPath = std::filesystem::absolute(Application::GetResourcePath()) / "SDK";
	pos = cmakeListsContent.find(engineSDKPathPlaceholder);
	while (pos != std::string::npos)
	{
		cmakeListsContent.replace(pos, engineSDKPathPlaceholder.size(), engineSDKPath.generic_string());

		pos = cmakeListsContent.find(engineSDKPathPlaceholder);
	}

	if (cmakeFile.is_open())
	{
		cmakeFile << cmakeListsContent;
		cmakeFile.close();
	}
	else
	{
		// Handle file opening errors appropriately
		throw std::runtime_error("Unable to open file for writing: " + cmakeList.string());
	}


	BuildSystem::ConfigureProject(m_currentProjectPath);
	BuildSystem::BuildProjectAssembly(m_currentProjectPath);

	JSON json = CreateProjectJson();

	std::filesystem::path projectFile = (m_currentProjectPath / m_currentProjectName).replace_extension(".solitudeproj");
	std::ofstream file((m_currentProjectPath / m_currentProjectName).replace_extension(".solitudeproj").string());
	if (file.is_open())
	{
		file << json.dump(4); // 4 spaces indentation
		file.close();
	}
	else
	{
		// Handle file opening errors appropriately
		throw std::runtime_error("Unable to open file for writing: " + m_currentProjectPath.string());
	}
	ProjectInfo project;
	project.Path = projectFile;
	m_projectList.push_back(project);
	SerialiseProjectList();
	m_isProjectLoaded = true;
}

void ProjectManager::CreateProjectFromPackage(std::filesystem::path projectPath)
{
	int error = 0;

    zip_t* archive = zip_open(
        m_currentPackageSource.string().c_str(),
        ZIP_RDONLY,
        &error
    );

    if (!archive)
        return;

    zip_int64_t count = zip_get_num_entries(archive, 0);

	std::filesystem::path projectFile;
	for (zip_uint64_t i = 0; i < count; ++i)
    {
        const char* entryName  = zip_get_name(archive, i, 0);
		if (!entryName)
		{
			continue;
		}

		std::filesystem::path outputPath = projectPath / entryName;

		// Directory entry
		if (outputPath.filename().empty())
		{
			std::filesystem::create_directories(outputPath);
			continue;
		}

		// Ensure parent exists
		std::filesystem::create_directories(outputPath.parent_path());

		// Open archive entry
		zip_file_t* file = zip_fopen_index(archive, i, 0);

		if (!file)
		{
			continue;
		}

		// Write file
		std::ofstream out(outputPath, std::ios::binary);

		if (!out)
		{
			zip_fclose(file);
			continue;
		}

		char buffer[8192];
		zip_int64_t bytesRead;

		while ((bytesRead = zip_fread(file, buffer, sizeof(buffer))) > 0)
		{
			out.write(buffer, bytesRead);
		}

		zip_fclose(file);

		if (outputPath.extension() == ".solitudeproj")
		{
			projectFile = outputPath;
		}
    }

    zip_discard(archive);

	if (projectFile.empty()) { return; }

	LoadProject(projectFile);
}

JSON ProjectManager::CreateProjectJson()
{
	JSON out;
	out["AssetsFolder"] = "Assets";
	time_t timestamp;
	std::time(&timestamp);
	out["LastModified"] = timestamp;
	//out["StartupScene"] = uuids::to_string(AssetHandle());
	return out;
}

ProjectInfo ProjectManager::GetProjectInfo(std::filesystem::path projectPath)
{
	ProjectInfo projectInfo;
	std::ifstream stream(projectPath);
	std::stringstream sstream;
	sstream << stream.rdbuf();

	JSON data = JSON::parse(sstream.str());

	projectInfo.Name = projectPath.stem().string();
	projectInfo.Path = projectPath;
	projectInfo.AssetsDirectoryPath = projectPath.parent_path() / data["AssetsFolder"].get<std::string>();
	if (data.contains("LastModified"))
	{
		projectInfo.LastModifiedTimestamp = data["LastModified"].get<time_t>();
	}
	/*auto handle = AssetHandle::from_string(data["StartupScene"].get<std::string>());
	if (handle.has_value())
	{
		projectInfo.StartupScene = handle.value();
	}*/
	return projectInfo;
}

void ProjectManager::SerialiseProjectList()
{
	JSON json;
	// Prevent duplicates
	std::vector<ProjectInfo> projectsToSerialise(m_projectList);
	m_projectList.clear();
	for (auto& project : projectsToSerialise)
	{
		bool projectNotInList = !ExistsInProjectList(project.Path);
		if (std::filesystem::exists(project.Path) && projectNotInList)
		{
			m_projectList.push_back(project);
		}
	}
	for (auto& project : m_projectList)
	{
		json["Projects"].push_back(project.Path);
	}
	std::ofstream file(Application::GetDataPath() / "ProjectList.json");
	if (file.is_open())
	{
		file << json.dump(4); // 4 spaces indentation
		file.close();
	}
	else
	{
		// Handle file opening errors appropriately
		throw std::runtime_error("Unable to open file for writing: " + (Application::GetDataPath() / "ProjectList.json").string());
	}
}

bool ProjectManager::ExistsInProjectList(std::filesystem::path projectPath)
{
	auto it = std::find_if(m_projectList.begin(), m_projectList.end(), [=](ProjectInfo project) { return project.Path == projectPath; });
	return it != m_projectList.end();
}

bool ProjectManager::ProjectEntry(const std::string& projectName, const std::string& projectPath, time_t timestamp, const ImVec2& size)
{
	ImGui::PushID(projectPath.c_str());
	ImGui::SetCursorPosX(30);
	ImGui::BeginChild("ProjectEntry", size, 0, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);

	ImVec2 avail = ImGui::GetContentRegionAvail();

	bool opened = ImGui::Selectable("##select", false, ImGuiSelectableFlags_AllowOverlap, avail);

	ImGui::SetCursorPos(ImVec2(10, 0));

	ImGui::PushFont(nullptr, 20.0f);
	ImGui::AlignTextToFramePadding();
	ImGui::TextUnformatted(projectName.c_str());
	ImGui::PopFont();

	ImVec2 buttonSize = ImVec2(50, 50);
	float buttonMarginRight = 60.0f;
	float prevCursorY = ImGui::GetCursorPosY();
	ImGui::SetCursorPos(ImVec2(avail.x - buttonMarginRight - (buttonSize.x / 2), (avail.y / 2) - (buttonSize.y / 2)));
	ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
	ImGui::PushFont(nullptr, 24.0f);
	if (ImGui::Button("X", buttonSize))
	{
		m_projectList.erase(std::find_if(m_projectList.begin(), m_projectList.end(), [=](ProjectInfo project) { return project.Path == projectPath; }));
		SerialiseProjectList();
	}
	ImGui::PopFont();
	ImGui::PopStyleColor();

	ImGui::SetCursorPosY(prevCursorY);
	ImGui::SetCursorPosX(10);
	ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(180, 180, 180, 255));
	ImGui::TextUnformatted(projectPath.c_str());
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
