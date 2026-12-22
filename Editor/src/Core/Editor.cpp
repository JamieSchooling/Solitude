#include "Core/Editor.h"

#include <Core/EntryPoint.h>

#include <Core/EventSystem.h>
#include <Rendering/Window.h>
#include <Core/ModuleLoader.h>

#include <iostream>

#include <Reflection/Reflection.h>
#include <Core/Logger.h>

#include "Build-System/BuildSystem.h"

Application* CreateApplication()
{
	return new Editor();
}

void Editor::Bootstrap()
{
	BuildSystem::Initialise();

	{
		AddSubsystem<EventSystem>(UpdatePhase::Always);
	}

	{
		WindowProps props;
		props.Title = "Solitude Editor - Project Manager";
		AddSubsystem<Window>(UpdatePhase::Always, props);
	}

	ImGuiContext* ctx = Window::Get().InitImGui();

	ImGui::SetCurrentContext(ctx);

	std::filesystem::path projectPath;

	/*for (auto arg : args)
	{
		if (ProjectManager::IsProjectFile(arg))
		{
			projectPath = arg;
		}
	}*/

	m_projectManager.Initialise(projectPath);

	while (!m_projectManager.IsProjectLoaded() && Window::Get().IsOpen())
	{
		PreUpdate();
		Update();
		m_projectManager.Update();
		PostUpdate();
		FinaliseUpdate();
	}

	s_projectDirectoryPath = m_projectManager.GetProjectPath();
	Window::Get().SetTitle("Solitude Editor - " + s_projectDirectoryPath.filename().string());

	BuildReflectionRegistry();
	LoadGameModule();
}

void Editor::Initialise()
{
}

void Editor::Run()
{
	while (Window::Get().IsOpen())
	{
		PreUpdate();
		Update();
		PostUpdate();
		FinaliseUpdate();
	}
}

void Editor::Shutdown()
{
	RemoveSubsystem<Window>();
	RemoveSubsystem<EventSystem>();
	m_projectManager.FreeProject();
	m_projectManager.SerialiseProjectData();
}

void Editor::BuildReflectionRegistry()
{
	ReflectionModule* engine = GetReflectionModule();
	for (auto [type, reflection] : engine->Types)
	{
		ReflectionRegistry::Get()[type] = reflection;
	}
	Logger::Info(ReflectionRegistry::Get().size());
}

void Editor::LoadGameModule()
{
	std::filesystem::path path = s_projectDirectoryPath / "Library" / "libGameAssembly";

	void* lib = ModuleLoader::Load(path.string().c_str());
	if (!lib)
	{
		return;
	}

	using HandshakeFn = ReflectionModule* (*)();
	auto fn = ModuleLoader::GetSymbol(lib, "Handshake");
	HandshakeFn Handshake = reinterpret_cast<HandshakeFn>(fn);
	ReflectionModule* gameReflection = Handshake();
	for (auto [type, reflection] : gameReflection->Types)
	{
		Logger::Info(reflection.Name);
		ReflectionRegistry::Get()[type] = reflection;
	}
}
