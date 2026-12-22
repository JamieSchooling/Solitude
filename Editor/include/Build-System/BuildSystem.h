#pragma once

#include <filesystem>

class BuildSystem
{
public:
	static void Initialise();
	static void ConfigureProject(std::filesystem::path projectPath);
	static void BuildProjectAssembly(std::filesystem::path projectPath);
};