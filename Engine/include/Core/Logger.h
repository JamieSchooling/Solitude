#pragma once

#include "Solitude.h"

#include <format>

class SLTD_API Logger
{
public:
	template <typename... Args>
	static void Info(std::format_string<Args...> fmt, Args&&... args)
	{
		InfoImpl(std::format(fmt, std::forward<Args>(args)...));
	}

	template <typename... Args>
	static void Error(std::format_string<Args...> fmt, Args&&... args)
	{
		ErrorImpl(std::format(fmt, std::forward<Args>(args)...));
	}

	template <typename... Args>
	static void Trace(std::format_string<Args...> fmt, Args&&... args)
	{
		TraceImpl(std::format(fmt, std::forward<Args>(args)...));
	}

	template <typename... Args>
	static void Warn(std::format_string<Args...> fmt, Args&&... args)
	{
		WarnImpl(std::format(fmt, std::forward<Args>(args)...));
	}

	template <typename... Args>
	static void Critical(std::format_string<Args...> fmt, Args&&... args)
	{
		CriticalImpl(std::format(fmt, std::forward<Args>(args)...));
	}

	template <typename... Args>
	static void Debug(std::format_string<Args...> fmt, Args&&... args)
	{
		DebugImpl(std::format(fmt, std::forward<Args>(args)...));
	}

private:
	static void InfoImpl(const std::string& message);
	static void ErrorImpl(const std::string& message);
	static void TraceImpl(const std::string& message);
	static void WarnImpl(const std::string& message);
	static void CriticalImpl(const std::string& message);
	static void DebugImpl(const std::string& message);

};