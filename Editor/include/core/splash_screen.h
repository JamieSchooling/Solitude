#pragma once

#include <functional>

#include "core/progress_tracker.h"

struct GLFWwindow;

class SplashScreen
{
public:
    void launch(std::function<void(ProgressTracker)> load_func);
    void launch(GLFWwindow* window, std::function<void(ProgressTracker)> load_func);

private:
    void run(GLFWwindow* window, std::function<void(ProgressTracker)> load_func);
    void render_frame(LoadingState& load_state);
};