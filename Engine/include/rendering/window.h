#pragma once

#include "solitude.h"

#include "core/subsystem.h"

#include <string>

#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

struct GLFWwindow;

struct SLTD_API WindowConfig : public SubsystemConfig
{
	const char* title = "Solace";
	int width = 1280;
	int height = 720;
};

enum class CursorMode
{
	Visible,
	Hidden,
	Disabled
};

class SLTD_API Window : public SingletonSubsystem<Window>
{
public:
	void start(const SubsystemConfig& config) override;
	void shutdown() override;

	void pre_app_update() override;
	void finalise_app_update() override;

	bool is_open();
	void set_title(std::string title);
	void close();

	inline float get_width() const { return m_width; }
	inline float get_height() const { return m_height; }
	inline float get_aspect_ratio() const { return m_aspect_ratio; }
	inline float current_time() const { return m_current_time; }
	inline float delta_time() const { return m_delta_time; }

	void set_cursor_mode(CursorMode mode);

	ImGuiContext* init_imgui();

	inline GLFWwindow* get_glfw_instance() { return m_glfw_instance; }
private:
	GLFWwindow* m_glfw_instance;
	const char* m_title;
	float m_width;
	float m_height;
	float m_aspect_ratio;
	float m_current_time;
	float m_prev_frame_time;
	float m_delta_time;
};