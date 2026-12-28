#pragma once

#include <filesystem>

#include "core/progress_tracker.h"

class BuildSystem
{
public:
	static void initialise(ProgressTracker progress = {});
	static void configure_project(std::filesystem::path project_path, ProgressTracker progress = {});
	static void build_project_assembly(std::filesystem::path project_path, ProgressTracker progress = {});
};