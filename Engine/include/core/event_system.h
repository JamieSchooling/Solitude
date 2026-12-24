#pragma once

#include <vector>

#include "solitude.h"

#include "core/subsystem.h"

struct Event;

class SLTD_API EventSystem : public SingletonSubsystem<EventSystem>
{
public:
	void start(const SubsystemConfig& config) override;
	void shutdown() override;

	void add_listener(Subsystem& subsystem);
	void add_listener(Subsystem* subsystem);
	void remove_listener(Subsystem& subsystem);

	void dispatch_event(Event& event);

	// TODO: Implement event queue for deferred events (e.g. End of frame, Next frame, in 0.5 secs) <- No idea how to schedule like that yet though
private:
	std::vector<Subsystem*> m_listener_systems;
};