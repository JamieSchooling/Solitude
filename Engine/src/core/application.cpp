#include "core/application.h"

#if defined(_WIN32)
#include <Windows.h>
#include <KnownFolders.h>
#include <ShlObj.h>
#endif

void Application::execute_lifecycle()
{
	bootstrap();
	initialise();
	run();
	shutdown();
}

bool Application::should_update(const RegisteredSubsystem& subsystem) const
{
	return true;
}

void Application::pre_update()
{
	for (auto subsystem : m_subsystems)
	{
		if (should_update(subsystem))
		{
			subsystem.instance->pre_app_update();
		}
	}
}

void Application::update()
{
	for (auto subsystem : m_subsystems)
	{
		if (should_update(subsystem))
		{
			subsystem.instance->on_app_update();
		}
	}
}

void Application::post_update()
{
	for (auto subsystem : m_subsystems)
	{
		if (should_update(subsystem))
		{
			subsystem.instance->post_app_update();
		}
	}
}

void Application::finalise_update()
{
	for (auto subsystem : m_subsystems)
	{
		if (should_update(subsystem))
		{
			subsystem.instance->finalise_app_update();
		}
	}
}

std::filesystem::path Application::get_resource_path()
{
	return std::filesystem::path("./resources").make_preferred();
}

std::filesystem::path Application::get_executable_directory()
{
#if defined(_WIN32)
	wchar_t buffer[MAX_PATH];
	GetModuleFileNameW(nullptr, buffer, MAX_PATH);
	return std::filesystem::path(buffer).parent_path();

#elif defined(__linux__)
	char buffer[PATH_MAX];
	ssize_t len = readlink("/proc/self/exe", buffer, sizeof(buffer) - 1);
	buffer[len] = '\0';
	return std::filesystem::path(buffer).parent_path();

#elif defined(__APPLE__)
	char buffer[1024];
	uint32_t size = sizeof(buffer);
	_NSGetExecutablePath(buffer, &size);
	return std::filesystem::path(buffer).parent_path();
#endif
}

#if defined(_WIN32)
std::filesystem::path Application::get_config_path()
{
	PWSTR path = nullptr;
	SHGetKnownFolderPath(FOLDERID_RoamingAppData, 0, nullptr, &path);

	auto config_path = std::filesystem::path(path ? path : L"") / "Solitude";

	if (!std::filesystem::exists(config_path))
	{
		std::filesystem::create_directory(config_path);
	}

	return config_path;
}

std::filesystem::path Application::get_data_path()
{
	PWSTR path = nullptr;
	SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &path);

	auto data_path = std::filesystem::path(path ? path : L"") / "Solitude";

	if (!std::filesystem::exists(data_path))
	{
		std::filesystem::create_directory(data_path);
	}

	return data_path;
}
#endif