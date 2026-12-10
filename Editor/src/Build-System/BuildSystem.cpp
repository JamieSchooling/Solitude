#include "Build-System/BuildSystem.h"

#include "Core/Editor.h"
#include "Core/Logger.h"

#include <reproc++/reproc.hpp>
#include <reproc++/run.hpp>
#include <reproc++/arguments.hpp>

#include <string>
#include <vector>

void BuildSystem::ConfigureProject(std::filesystem::path projectPath)
{
	std::filesystem::path cmake = Application::GetResourcePath() / "bin" / "third-party" / "cmake" / "bin" / "cmake.exe";
	std::filesystem::path libPath = projectPath / "Library";
	std::filesystem::path build = libPath / "build";
	std::vector<std::string> args = { cmake.string(), "-S", libPath.string(), "-B", build.string() };

	reproc::options options;
	options.redirect.out.type = reproc::redirect::parent;
	options.redirect.err.type = reproc::redirect::parent;

	Logger::Info("Running CMake...");

	auto [status, ec] = reproc::run(args, options);

	if (ec)
	{
		Logger::Error("Process failed to launch: {}", ec.message());
	}

	Logger::Info("Process exited with status: {}", status);
}

void BuildSystem::BuildProjectAssembly(std::filesystem::path projectPath)
{
	std::filesystem::path cmake = Application::GetResourcePath() / "bin" / "third-party" / "cmake" / "bin" / "cmake.exe";
	std::filesystem::path libPath = projectPath / "Library";
	std::filesystem::path build = libPath / "build";
	std::vector<std::string> args = { cmake.string(), "--build", build.string(), "--config Debug" };

	reproc::options options;
	options.redirect.out.type = reproc::redirect::parent;
	options.redirect.err.type = reproc::redirect::parent;

	Logger::Info("Building DLL...");

	auto [status, ec] = reproc::run(args, options);

	if (ec)
	{
		Logger::Error("Process failed to launch: {}", ec.message());
	}

	Logger::Info("Process exited with status: {}", status);
}
