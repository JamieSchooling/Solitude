#include "core/progress_tracker.h"

void LoadingState::set_status(const std::string& text, float progress)
{
	{
		std::lock_guard<std::mutex> lock(status_mutex);
		status_text = text;
	}
	total_progress.store(progress);
}

bool ProgressTracker::is_active() const
{ 
	return m_state != nullptr; 
}

void ProgressTracker::set_progress(float local_fraction, std::string_view status) const
{
	if (!is_active()) 
	{
		return;
	}
	
	float clamped = local_fraction < 0.0F ? 0.0F : (local_fraction > 1.0F ? 1.0F : local_fraction);
	float global = m_start + (m_end - m_start) * clamped;
	if (status.empty()) 
	{
		m_state->total_progress.store(global);
	} 
	else
	{
		m_state->set_status(std::string(status), global);
	}
}

ProgressTracker ProgressTracker::sub_range(float sub_start, float sub_end) const 
{
	if (!m_state)
	{
		return {};
	}
		
	float range = m_end - m_start;
	return ProgressTracker(m_state, m_start + range * sub_start, m_start + range * sub_end);
}
