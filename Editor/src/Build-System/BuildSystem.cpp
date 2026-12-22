#include "Build-System/BuildSystem.h"

#include "Core/Editor.h"
#include "Core/Logger.h"

#include <reproc++/reproc.hpp>
#include <reproc++/run.hpp>
#include <reproc++/arguments.hpp>

#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <zip.h>

void BuildSystem::Initialise()
{
	std::filesystem::path outputLocation = Application::GetDataPath() / "bin" / "third-party";
	if (std::filesystem::exists(outputLocation / "mingw64" / "bin" / "g++.exe"))
	{
		return;
	}

	std::string url = "https://github.com/brechtsanders/winlibs_mingw/releases/download/16.2.0posix-23.1.3-14.0.0-ucrt-r3/winlibs-x86_64-posix-seh-gcc-16.2.0-mingw-w64ucrt-14.0.0-r3.zip";
	std::filesystem::path downloadLocation = Application::GetDataPath() / "tmp" / "winlibs-x86_64-posix-seh-gcc-16.2.0-mingw-w64ucrt-14.0.0-r3.zip";

	if (!std::filesystem::exists(downloadLocation.parent_path()))
	{
		std::filesystem::create_directory(downloadLocation.parent_path());
	}

	std::vector<std::string> args = { "curl", "-fL", url, "-o", downloadLocation.string() };

	reproc::options options;
	options.redirect.out.type = reproc::redirect::parent;
	options.redirect.err.type = reproc::redirect::parent;

	auto [status, ec] = reproc::run(args, options);

	if (ec)
	{
		Logger::Error("Process failed to launch: {}", ec.message());
	}

	Logger::Info("Process exited with status: {}", status);

	int error = 0;

    zip_t* archive = zip_open(
        downloadLocation.string().c_str(),
        ZIP_RDONLY,
        &error
    );

    if (!archive)
        return;

    zip_int64_t count = zip_get_num_entries(archive, 0);

	for (zip_uint64_t i = 0; i < count; ++i)
    {
        const char* entryName  = zip_get_name(archive, i, 0);
		if (!entryName)
		{
			continue;
		}

		std::filesystem::path outputPath = outputLocation / entryName;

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
    }

    zip_discard(archive);

	std::filesystem::remove_all(downloadLocation.parent_path());
}

void BuildSystem::ConfigureProject(std::filesystem::path projectPath)
{
	std::filesystem::path cmake = Application::GetResourcePath() / "bin" / "third-party" / "cmake" / "bin" / "cmake.exe";
	std::filesystem::path libPath = projectPath / "Library";
	std::filesystem::path build = libPath / "build";
	std::filesystem::path gccPath = Application::GetDataPath() / "bin" / "third-party" / "mingw64" / "bin" / "gcc.exe";
	std::filesystem::path gxxPath = Application::GetDataPath() / "bin" / "third-party" / "mingw64" / "bin" / "g++.exe";
	std::vector<std::string> args = 
	{ 
		cmake.string(), 
		"-G Ninja", 
		"-D", "CMAKE_C_COMPILER='" + gccPath.string() + "'", 
		"-D", "CMAKE_CXX_COMPILER='" + gxxPath.string() + "'",
		"-S", libPath.string(), 
		"-B", build.string() 
	};

	reproc::options options;
	options.redirect.out.type = reproc::redirect::parent;
	options.redirect.err.type = reproc::redirect::parent;

	Logger::Info("Running CMake...");

	std::stringstream s;
	for (auto arg : args)
	{
		s << arg;
		s << " ";
	}
	Logger::Info(s.str());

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
