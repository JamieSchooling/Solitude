#pragma once

#include <atomic>
#include <thread>
#include <chrono>
#include <string>
#include <mutex>

struct LoadingState 
{
    std::atomic<float> total_progress { 0.0f };
    std::atomic<bool> done { false };
    std::mutex status_mutex;
    std::string status_text = "Initializing...";

    void set_status(const std::string& text, float progress);
};

class ProgressTracker 
{
public:
    ProgressTracker() = default;
    explicit ProgressTracker(LoadingState* state) : m_state(state) {}

    bool is_active() const;

    void set_progress(float local_fraction, std::string_view status = {}) const;

    ProgressTracker sub_range(float sub_start, float sub_end) const;

private:
    ProgressTracker(LoadingState* state, float start, float end)
        : m_state(state), m_start(start), m_end(end) {}

    LoadingState* m_state = nullptr;
    float m_start = 0.0f;
    float m_end = 1.0f;
};