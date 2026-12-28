#pragma once

#include "solitude.h"

#include "core/event.h"

struct SLTD_API SubsystemConfig {};

class SLTD_API Subsystem
{
public:
	virtual void start(const SubsystemConfig& config) = 0;
	virtual void shutdown() = 0;

	virtual void pre_app_update() {}
	virtual void on_app_update() {}
	virtual void post_app_update() {}
	virtual void finalise_app_update() {}

	virtual void on_event(Event& event) {}
protected:
	Subsystem() = default;
	~Subsystem() = default;
};

template<typename Derived>
class SLTD_API SingletonSubsystem : public Subsystem
{
public:
	static Derived& get()
	{
		static Derived instance;
		return instance;
	}
protected:
	SingletonSubsystem() = default;
	~SingletonSubsystem() = default;
};