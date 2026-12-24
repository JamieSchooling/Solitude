#pragma once

#include <filesystem>

class BuildSystem
{
public:
	static void initialise();
	static void configure_project(std::filesystem::path project_path);
	static void build_project_assembly(std::filesystem::path project_path);
};