#include "Core/Logger.h"

#include <spdlog/spdlog.h>

void Logger::InfoImpl(const std::string& message)
{
	spdlog::info("{}", message);
}

void Logger::ErrorImpl(const std::string& message)
{
	spdlog::error("{}", message);
}

void Logger::TraceImpl(const std::string& message)
{
	spdlog::trace("{}", message);
}

void Logger::WarnImpl(const std::string& message)
{
	spdlog::warn("{}", message);
}

void Logger::CriticalImpl(const std::string& message)
{
	spdlog::error("{}", message);
}

void Logger::DebugImpl(const std::string& message)
{
	spdlog::debug("{}", message);
}