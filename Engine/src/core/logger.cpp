#include "core/logger.h"

#include <spdlog/spdlog.h>

void Logger::info_impl(std::string_view message)
{
	spdlog::info("{}", message);
}

void Logger::error_impl(std::string_view message)
{
	spdlog::error("{}", message);
}

void Logger::trace_impl(std::string_view message)
{
	spdlog::trace("{}", message);
}

void Logger::warn_impl(std::string_view message)
{
	spdlog::warn("{}", message);
}

void Logger::critical_impl(std::string_view message)
{
	spdlog::critical("{}", message);
}

void Logger::debug_impl(std::string_view message)
{
	spdlog::debug("{}", message);
}