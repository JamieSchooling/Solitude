#pragma once

#include "Core/EntryPoint.h"
#include "Core/Application.h"
#include "Core/ProjectManager.h"

class Editor : public Application
{
public:
	void Bootstrap() override;
	void Initialise() override;
	void Run() override;
	void Shutdown() override;

	inline static std::filesystem::path ProjectDirectoryPath() { return s_projectDirectoryPath; }
private:
	ProjectManager m_projectManager;
	inline static std::filesystem::path s_projectDirectoryPath;

	void BuildReflectionRegistry();
	void LoadGameModule();
};