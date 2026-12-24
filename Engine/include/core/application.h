#pragma once

#include "solitude.h"

#include <filesystem>
#include <vector>

#include "core/subsystem.h"

enum class UpdatePhase
{
	always,
	simulation
};

struct RegisteredSubsystem
{
	Subsystem* instance;
	UpdatePhase phase;
};

class SLTD_API Application
{
public:
	void execute_lifecycle();

	virtual void bootstrap() {}
	virtual void initialise() = 0;
	virtual void run() = 0;
	virtual void shutdown() = 0;

	static std::filesystem::path get_resource_path();
	static std::filesystem::path get_config_path();
	static std::filesystem::path get_data_path();
	static std::filesystem::path get_executable_directory();

protected:
	template<typename T, typename = std::enable_if_t<std::is_base_of<SingletonSubsystem<T>, T>::value>>
	void add_subsystem(UpdatePhase phase, const SubsystemConfig& config = {})
	{
		T& subsystem = T::get();
		RegisteredSubsystem system;
		system.instance = &subsystem;
		system.phase = phase;
		subsystem.start(config);
		m_subsystems.push_back(system);
	}

	template<typename T, typename = std::enable_if_t<std::is_base_of<SingletonSubsystem<T>, T>::value>>
	void remove_susbsystem()
	{
		T& subsystem = T::get();
		auto it = std::find_if(m_subsystems.begin(), m_subsystems.end(),
			[&subsystem](const RegisteredSubsystem& s)
		{
			return s.instance == &subsystem;
		}
		);
		if (it != m_subsystems.end())
		{
			subsystem.shutdown();
			m_subsystems.erase(it);
		}
	}

	virtual bool should_update(const RegisteredSubsystem& subsystem) const;
	void pre_update();
	void update();
	void post_update();
	void finalise_update();
private:
	std::vector<RegisteredSubsystem> m_subsystems;
};

extern Application* create_application();