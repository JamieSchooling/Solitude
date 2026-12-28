#include "core/editor.h"

#include <core/entry_point.h>

#include <core/event_system.h>
#include <rendering/window.h>
#include <core/module_loader.h>

#include <iostream>

#include <reflection/reflection.h>
#include <core/logger.h>

#include "build_system/build_system.h"

#include "core/splash_screen.h"
#include "core/progress_tracker.h"

#include <ecs/ecs.h>
Application* create_application()
{
	return new Editor();
}

void Editor::bootstrap()
{
	SplashScreen splash;
	splash.launch([](ProgressTracker progress) 
	{
		BuildSystem::initialise(progress.sub_range(0.0F, 1.0F));
	});

	{
		add_subsystem<EventSystem>(UpdatePhase::always);
	}
	
	{
		WindowConfig config;
		config.title = "Solitude Editor - Project Manager";
		add_subsystem<Window>(UpdatePhase::always, config);
	}
	
	ImGuiContext* context = Window::get().init_imgui();
	
	ImGui::SetCurrentContext(context);
	
	std::filesystem::path project_path;

	/*for (auto arg : args)
	{
		if (ProjectManager::is_project_file(arg))
		{
			project_path = arg;
		}
	}*/

	m_project_manager.initialise(project_path);

	while (!m_project_manager.is_project_loaded() && Window::get().is_open())
	{
		pre_update();
		update();
		m_project_manager.update();
		post_update();
		finalise_update();
	}

	s_project_directory_path = m_project_manager.get_project_path();
	
	splash.launch(Window::get().get_glfw_instance(), [this](ProgressTracker progress) 
	{
		progress.set_progress(0.0F, "Configuring...");
		BuildSystem::configure_project(s_project_directory_path, progress.sub_range(0.0F, 0.5F));
		progress.set_progress(0.5F, "Building...");
		BuildSystem::build_project_assembly(s_project_directory_path, progress.sub_range(0.5F, 1.0F));
		progress.set_progress(1.0F);
	});

	Window::get().set_title("Solitude Editor - " + s_project_directory_path.filename().string());

	build_reflection_registry();
	load_game_module();
}

void Editor::initialise()
{
}

void Editor::run()
{
	while (Window::get().is_open())
	{
		pre_update();
		update();
		post_update();
		finalise_update();
	}
}

void Editor::shutdown()
{
	remove_subsystem<Window>();
	remove_subsystem<EventSystem>();

	m_project_manager.free_project();
	m_project_manager.serialise_project_data();
}

void Editor::build_reflection_registry()
{
	ReflectionModule* engine = get_reflection_module();
	for (auto [type, reflection] : engine->types)
	{
		ReflectionRegistry::get()[type] = reflection;
	}
	ModuleECSRegistry* engine_components = get_module_ecs_registry();
	for (auto [type, factory] : engine_components->storage_factories)
	{
		ComponentRegistry::get()[type] = factory;
	}
	Logger::info(ComponentRegistry::get().size());
}

void Editor::load_game_module()
{
	std::filesystem::path path = s_project_directory_path / "Library" / "libGameAssembly";

	void* lib = ModuleLoader::load(path.string().c_str());
	if (!lib)
	{
		return;
	}

	using HandshakeFn = ReflectionModule * (*)();
	auto func = ModuleLoader::get_symbol(lib, "handshake");
	auto handshake = reinterpret_cast<HandshakeFn>(func);
	ReflectionModule* game_reflection = handshake();
	for (auto [type, reflection] : game_reflection->types)
	{
		Logger::info(reflection.name);
		ReflectionRegistry::get()[type] = reflection;
	}
}
