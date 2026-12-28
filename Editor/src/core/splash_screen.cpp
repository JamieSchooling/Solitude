#include "core/splash_screen.h"

#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include <core/logger.h>

#include <thread>
#include <mutex>
#include <chrono>

void SplashScreen::launch(std::function<void(ProgressTracker)> load_func)
{
    if (!glfwInit())
	{
		return;
	}

    glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    constexpr int splash_width = 500;
    constexpr int splash_height = 250;

    GLFWwindow* window = glfwCreateWindow(splash_width, splash_height, "Solitude Editor", nullptr, nullptr);

    glfwDefaultWindowHints();

    if (!window)
	{
		return;
	}
    
	const GLFWvidmode* mode = glfwGetVideoMode(glfwGetPrimaryMonitor());

    glfwSetWindowPos(window, (mode->width - splash_width) / 2, (mode->height - splash_height) / 2);

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
    {
        Logger::error("Failed to initialise GLAD");
        glfwDestroyWindow(window);
        return;
    }

    IMGUI_CHECKVERSION();

    ImGuiContext* splash_imgui = ImGui::CreateContext();
    ImGui::SetCurrentContext(splash_imgui);

    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 460");

    run(window, std::move(load_func));

    ImGui::SetCurrentContext(splash_imgui);

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();

    ImGui::DestroyContext(splash_imgui);
    glfwDestroyWindow(window);
}

void SplashScreen::launch(GLFWwindow* window, std::function<void(ProgressTracker)> load_func)
{
    if (!window)
    {
		return;
	}

    run(window, std::move(load_func));
}

void SplashScreen::run(GLFWwindow* window, std::function<void(ProgressTracker)> load_func)
{
    LoadingState load_state;

    std::thread worker([&load_state, load_func = std::move(load_func)]() mutable
    {
        ProgressTracker progress_root(&load_state);
        load_func(progress_root.sub_range(0.0F, 1.0F));
        load_state.done.store(true);
    });

    while (!glfwWindowShouldClose(window) && !load_state.done.load())
    {
        glfwPollEvents();

        render_frame(load_state);

        glfwSwapBuffers(window);
    }

    worker.join();
}

void SplashScreen::render_frame(LoadingState& load_state)
{
	glClearDepth(1.0);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    constexpr int splash_width = 500;
    constexpr int splash_height = 250;

	const ImVec2 display_size = ImGui::GetIO().DisplaySize;

    ImGui::SetNextWindowPos(ImVec2((display_size.x - splash_width) * 0.5F, (display_size.y - splash_height) * 0.5F));

	ImGui::SetNextWindowSize(ImVec2(static_cast<float>(splash_width), static_cast<float>(splash_height)));

    constexpr ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoSavedSettings;

    ImGui::Begin("SplashScreen", nullptr, flags);

    ImGui::SetCursorPosY(60.0F);

    const char* title = "Solitude";

    ImGui::SetCursorPosX((splash_width - ImGui::CalcTextSize(title).x) * 0.5F);

    ImGui::TextUnformatted(title);

    ImGui::SetCursorPosY(splash_height - 75.0F);

    {
        std::lock_guard<std::mutex> lock(load_state.status_mutex);
        ImGui::TextUnformatted(load_state.status_text.c_str());
    }

    ImGui::ProgressBar(load_state.total_progress.load(), ImVec2(-1.0F, 20.0F));

    ImGui::End();

    ImGui::Render();

    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}