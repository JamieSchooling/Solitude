#include "core/event_system.h"

#include "core/event.h"

void EventSystem::start(const SubsystemConfig& config)
{
}

void EventSystem::shutdown()
{
	m_listener_systems.clear();
}

void EventSystem::add_listener(Subsystem& subsystem)
{
	m_listener_systems.push_back(&subsystem);
}

void EventSystem::add_listener(Subsystem* subsystem)
{
	m_listener_systems.push_back(subsystem);
}

void EventSystem::remove_listener(Subsystem& subsystem)
{
	m_listener_systems.erase(std::ranges::find(m_listener_systems.begin(), m_listener_systems.end(), &subsystem));
}

void EventSystem::dispatch_event(Event& event)
{
	for (auto it = m_listener_systems.rbegin(); it != m_listener_systems.rend(); it++)
	{
		auto listener = *it;
		listener->on_event(event);
		if (event.handled) break;
	}
}
