#include "build_system/build_system.h"

#include "core/editor.h"
#include "core/logger.h"

#include <reproc++/reproc.hpp>
#include <reproc++/run.hpp>
#include <reproc++/arguments.hpp>

#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <zip.h>

void BuildSystem::initialise(ProgressTracker progress)
{
	progress.set_progress(0.0F);
	std::filesystem::path output_location = Application::get_data_path() / "bin" / "third_party";
	if (std::filesystem::exists(output_location / "mingw64" / "bin" / "g++.exe"))
	{
		progress.set_progress(1.0F);
		return;
	}

	progress.set_progress(0.0F, "Downloading Compiler...");
	std::string_view url = "https://github.com/brechtsanders/winlibs_mingw/releases/download/16.2.0posix-23.1.3-14.0.0-ucrt-r3/winlibs-x86_64-posix-seh-gcc-16.2.0-mingw-w64ucrt-14.0.0-r3.zip";
	std::filesystem::path download_location = Application::get_data_path() / "tmp" / "winlibs-x86_64-posix-seh-gcc-16.2.0-mingw-w64ucrt-14.0.0-r3.zip";
	
	if (!std::filesystem::exists(download_location.parent_path()))
	{
		std::filesystem::create_directory(download_location.parent_path());
	}
	
	std::vector<std::string> args = { "curl", "-fL", "-#", url.data(), "-o", download_location.string() };
	
	reproc::options options;
	options.redirect.out.type = reproc::redirect::discard;
	options.redirect.err.type = reproc::redirect::pipe;
	
	reproc::process proc;
    if (std::error_code ec = proc.start(args, options))
	{
		Logger::error("Process failed to launch: {}", ec.message());
		return;
	}

    reproc::drain(proc, reproc::sink::null, 
	[&](reproc::stream, const uint8_t* data, size_t size) -> std::error_code 
	{
        std::string_view chunk(reinterpret_cast<const char*>(data), size);
        if (auto pct = chunk.rfind('%'); pct != std::string_view::npos && pct >= 5) 
		{
            const char* begin = chunk.data() + pct - 5;
            while (begin < chunk.data() + pct && *begin == ' ') 
			{
				++begin;
			}
            
            float val = 0.0f;
            if (std::from_chars(begin, chunk.data() + pct, val).ec == std::errc{}) 
			{
                progress.set_progress((val / 100.0F) * 0.5F);
            }
        }
        return {};
    });

    auto [status, ec] = proc.wait(reproc::infinite);
	
	if (ec)
	{
		Logger::error("Process failed to launch: {}", ec.message());
	}
	
	Logger::info("Process exited with status: {}", status);
	
	progress.set_progress(0.5F, "Installing Compiler...");

	int error = 0;
	
	zip_t* archive = zip_open(
		download_location.string().c_str(),
		ZIP_RDONLY,
		&error
	);
	
	if (!archive)
	{
		return;
	}
	
	zip_int64_t count = zip_get_num_entries(archive, 0);

	float increment = 0.5f / count;
	
	for (zip_uint64_t i = 0; i < count; ++i)
	{
		progress.set_progress(0.5F + (increment * i));
		const char* entry_name = zip_get_name(archive, i, 0);
		if (!entry_name)
		{
			continue;
		}
		
		std::filesystem::path output_path = output_location / entry_name;
		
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
	}

	zip_discard(archive);

	std::filesystem::remove_all(download_location.parent_path());
}

void BuildSystem::configure_project(std::filesystem::path project_path, ProgressTracker progress)
{
	std::filesystem::path cmake = Application::get_resource_path() / "bin" / "third_party" / "cmake" / "bin" / "cmake.exe";
	std::filesystem::path lib_path = project_path / "Library";
	std::filesystem::path build = lib_path / "build";
	std::filesystem::path gcc_path = Application::get_data_path() / "bin" / "third_party" / "mingw64" / "bin" / "gcc.exe";
	std::filesystem::path gxx_path = Application::get_data_path() / "bin" / "third_party" / "mingw64" / "bin" / "g++.exe";
	std::vector<std::string> args =
	{
		cmake.string(),
		"-G Ninja",
		"-D", "CMAKE_C_COMPILER='" + gcc_path.string() + "'",
		"-D", "CMAKE_CXX_COMPILER='" + gxx_path.string() + "'",
		"-S", lib_path.string(),
		"-B", build.string()
	};

	reproc::options options;
	options.redirect.out.type = reproc::redirect::pipe;
	options.redirect.err.type = reproc::redirect::discard;

	reproc::process proc;
    if (std::error_code ec = proc.start(args, options))
	{
		Logger::error("Process failed to launch: {}", ec.message());
		return;
	}

    int steps = 0;
    reproc::drain(proc, [&](reproc::stream, const uint8_t* data, size_t size) -> std::error_code 
	{
        std::string_view chunk(reinterpret_cast<const char*>(data), size);
        if (auto dash = chunk.rfind("-- "); dash != std::string_view::npos) 
		{
            progress.set_progress(0.95F * (1.0F - 1.0F / (1.0F + ++steps * 0.15F)));
        }
        return {};
    }, reproc::sink::null);

    auto [status, ec] = proc.wait(reproc::infinite);

	if (ec)
	{
		Logger::error("Process failed to launch: {}", ec.message());
	}

	Logger::info("Process exited with status: {}", status);
}

void BuildSystem::build_project_assembly(std::filesystem::path project_path, ProgressTracker progress)
{
	std::filesystem::path cmake = Application::get_resource_path() / "bin" / "third_party" / "cmake" / "bin" / "cmake.exe";
	std::filesystem::path lib_path = project_path / "Library";
	std::filesystem::path build = lib_path / "build";
	std::vector<std::string> args = { cmake.string(), "--build", build.string(), "--config Debug" };
	std::map<std::string, std::string> env = {
		{ "NINJA_STATUS", "[%p] " }
	};

	reproc::options options;
	options.redirect.out.type = reproc::redirect::pipe;
	options.redirect.err.type = reproc::redirect::discard;
	options.env.extra = env;

	reproc::process proc;
    if (std::error_code ec = proc.start(args, options))
	{
		Logger::error("Process failed to launch: {}", ec.message());
		return;
	}

	reproc::drain(proc, [&](reproc::stream, const uint8_t* data, size_t size) -> std::error_code 
	{
        std::string_view chunk(reinterpret_cast<const char*>(data), size);
        if (auto pct = chunk.rfind('%'); pct != std::string_view::npos) 
		{
            if (auto open = chunk.rfind('[', pct); open != std::string_view::npos && pct - open <= 6) 
			{
                const char* begin = chunk.data() + open + 1;
                while (begin < chunk.data() + pct && *begin == ' ') 
				{
					++begin;
				}

                float val = 0.0F;
                if (std::from_chars(begin, chunk.data() + pct, val).ec == std::errc{}) 
				{
                    progress.set_progress(val / 100.0F);
                }
            }
        }
        return {};
    }, reproc::sink::null);

    auto [status, ec] = proc.wait(reproc::infinite);

	if (ec)
	{
		Logger::error("Process failed to launch: {}", ec.message());
	}

	Logger::info("Process exited with status: {}", status);
}
