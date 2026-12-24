#pragma once

#include "solitude.h"

#include <format>

class SLTD_API Logger
{
public:
	template <typename... Args>
	static void info(std::format_string<Args...> format, Args&&... args)
	{
		info_impl(std::format(format, std::forward<Args>(args)...));
	}

	template <typename T>
	static void info(T message)
	{
		info_impl(std::format("{}", message));
	}

	template <typename... Args>
	static void error(std::format_string<Args...> format, Args&&... args)
	{
		error_impl(std::format(format, std::forward<Args>(args)...));
	}

	template <typename T>
	static void error(T message)
	{
		error_impl(std::format("{}", message));
	}

	template <typename... Args>
	static void trace(std::format_string<Args...> format, Args&&... args)
	{
		trace_impl(std::format(format, std::forward<Args>(args)...));
	}

	template <typename T>
	static void trace(T message)
	{
		trace_impl(std::format("{}", message));
	}

	template <typename... Args>
	static void warn(std::format_string<Args...> format, Args&&... args)
	{
		warn_impl(std::format(format, std::forward<Args>(args)...));
	}

	template <typename T>
	static void warn(T message)
	{
		warn_impl(std::format("{}", message));
	}

	template <typename... Args>
	static void critical(std::format_string<Args...> format, Args&&... args)
	{
		critical_impl(std::format(format, std::forward<Args>(args)...));
	}

	template <typename T>
	static void critical(T message)
	{
		critical_impl(std::format("{}", message));
	}

	template <typename... Args>
	static void debug(std::format_string<Args...> format, Args&&... args)
	{
		debug_impl(std::format(format, std::forward<Args>(args)...));
	}

	template <typename T>
	static void debug(T message)
	{
		debug_impl(std::format("{}", message));
	}

private:
	static void info_impl(std::string_view message);
	static void error_impl(std::string_view message);
	static void trace_impl(std::string_view message);
	static void warn_impl(std::string_view message);
	static void critical_impl(std::string_view message);
	static void debug_impl(std::string_view message);

};