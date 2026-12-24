#include "rendering/window.h"

#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <iostream>
#include "core/event.h"
#include "core/event_system.h"
#include "core/logger.h"

void Window::start(const SubsystemConfig& config)
{
	const WindowConfig& window_config = static_cast<const WindowConfig&>(config);

	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	glfwWindowHint(GLFW_DEPTH_BITS, 24);

	m_glfw_instance = glfwCreateWindow(window_config.width, window_config.height, window_config.title, NULL, NULL);
	glfwSetWindowUserPointer(m_glfw_instance, static_cast<void*>(this));

	m_title = window_config.title;
	m_width = window_config.width;
	m_height = window_config.height;
	m_aspect_ratio = m_width / m_height;

	if (m_glfw_instance == nullptr)
	{
		Logger::error("Failed to create GLFW window.");
		glfwTerminate();
		return;
	}
	glfwMakeContextCurrent(m_glfw_instance);

	if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
	{
		Logger::error("Failed to initialize GLAD");
		return;
	}

	glViewport(0, 0, window_config.width, window_config.height);
	glEnable(GL_CULL_FACE);
	glEnable(GL_DEPTH_TEST);

	glfwSetWindowCloseCallback(m_glfw_instance, [](GLFWwindow* window)
	{
		Event e;
		e.type = EventType::WindowClose;
		EventSystem::get().dispatch_event(e);
		if (e.handled)
		{
			glfwSetWindowShouldClose(window, GLFW_FALSE);
		}
	});

	glfwSetFramebufferSizeCallback(m_glfw_instance, [](GLFWwindow* window, int width, int height)
	{
		auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
		glViewport(0, 0, width, height);
		self->m_width = width;
		self->m_height = height;
		self->m_aspect_ratio = self->m_width / self->m_height;

		Event e;
		e.type = EventType::WindowResize;
		e.data = Event::WindowResizeData{ .width = width, .height = height };
		EventSystem::get().dispatch_event(e);
	});

	glfwSetWindowPosCallback(m_glfw_instance, [](GLFWwindow* window, int x, int y)
	{
		Event e;
		e.type = EventType::WindowMove;
		e.data = Event::WindowMoveData{.pos_x = x, .pos_y = y };
		EventSystem::get().dispatch_event(e);
	});

	glfwSetWindowFocusCallback(m_glfw_instance, [](GLFWwindow* window, int focused)
	{
		Event e;
		e.type = focused == GLFW_TRUE ? EventType::WindowFocusGained : EventType::WindowFocusLost;
		EventSystem::get().dispatch_event(e);
	});

	glfwSetKeyCallback(m_glfw_instance, [](GLFWwindow* window, int key, int scancode, int action, int mods)
	{
		Event e;
		e.type = EventType::InputKey;
		e.data = Event::InputKeyData{ .key = key, .action = action };
		EventSystem::get().dispatch_event(e);
	});

	glfwSetMouseButtonCallback(m_glfw_instance, [](GLFWwindow* window, int button, int action, int mods)
	{
		Event e;
		e.type = EventType::InputMouseButton;
		e.data = Event::InputMouseButtonData{ .button = button, .action = action };
		EventSystem::get().dispatch_event(e);
	});

	glfwSetCursorPosCallback(m_glfw_instance, [](GLFWwindow* window, double x, double y)
	{
		Event e;
		e.type = EventType::InputMouseMove;
		e.data = Event::InputMouseMoveData{ .mouse_x = x, .mouse_y = y };
		EventSystem::get().dispatch_event(e);
	});
}

void Window::shutdown()
{
	glfwTerminate();
}

void Window::pre_app_update()
{
	glClearDepth(1.0);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	m_current_time = glfwGetTime();
	m_delta_time = m_current_time - m_prev_frame_time;

	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();
}

void Window::finalise_app_update()
{
	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

	m_prev_frame_time = m_current_time; 
	glFinish();
	glfwSwapBuffers(m_glfw_instance);
	glfwPollEvents();
}

bool Window::is_open()
{
	return !glfwWindowShouldClose(m_glfw_instance);
}

void Window::set_title(std::string title)
{
	glfwSetWindowTitle(m_glfw_instance, title.c_str());
}

void Window::close()
{
	glfwSetWindowShouldClose(m_glfw_instance, GLFW_TRUE);
}

void Window::set_cursor_mode(CursorMode mode)
{
	switch (mode)
	{
	case CursorMode::Visible:
		glfwSetInputMode(m_glfw_instance, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
		break;
	case CursorMode::Hidden:
		glfwSetInputMode(m_glfw_instance, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);
		break;
	case CursorMode::Disabled:
		glfwSetInputMode(m_glfw_instance, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
		break;
	}
}

ImGuiContext* Window::init_imgui()
{
	IMGUI_CHECKVERSION();
	ImGuiContext* ctx = ImGui::CreateContext();

	ImGui_ImplGlfw_InitForOpenGL(m_glfw_instance, true);
	ImGui_ImplOpenGL3_Init("#version 460");

	return ctx;
}
