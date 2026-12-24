#pragma once

#include "core/application.h"
#include "core/project_manager.h"

class Editor : public Application
{
public:
	void bootstrap() override;
	void initialise() override;
	void run() override;
	void shutdown() override;

	inline static std::filesystem::path project_directory_path() { return s_project_directory_path; }
private:
	ProjectManager m_project_manager;
	inline static std::filesystem::path s_project_directory_path;

	void build_reflection_registry();
	void load_game_module();
};