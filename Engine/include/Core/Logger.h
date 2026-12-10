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

	template <typename T>
	static void Info(T msg)
	{
		InfoImpl(std::format("{}", msg));
	}

	template <typename... Args>
	static void Error(std::format_string<Args...> fmt, Args&&... args)
	{
		ErrorImpl(std::format(fmt, std::forward<Args>(args)...));
	}

	template <typename T>
	static void Error(T msg)
	{
		ErrorImpl(std::format("{}", msg));
	}

	template <typename... Args>
	static void Trace(std::format_string<Args...> fmt, Args&&... args)
	{
		TraceImpl(std::format(fmt, std::forward<Args>(args)...));
	}

	template <typename T>
	static void Trace(T msg)
	{
		TraceImpl(std::format("{}", msg));
	}

	template <typename... Args>
	static void Warn(std::format_string<Args...> fmt, Args&&... args)
	{
		WarnImpl(std::format(fmt, std::forward<Args>(args)...));
	}

	template <typename T>
	static void Warn(T msg)
	{
		WarnImpl(std::format("{}", msg));
	}

	template <typename... Args>
	static void Critical(std::format_string<Args...> fmt, Args&&... args)
	{
		CriticalImpl(std::format(fmt, std::forward<Args>(args)...));
	}

	template <typename T>
	static void Critical(T msg)
	{
		CriticalImpl(std::format("{}", msg));
	}

	template <typename... Args>
	static void Debug(std::format_string<Args...> fmt, Args&&... args)
	{
		DebugImpl(std::format(fmt, std::forward<Args>(args)...));
	}

	template <typename T>
	static void Debug(T msg)
	{
		DebugImpl(std::format("{}", msg));
	}

private:
	static void InfoImpl(const std::string& message);
	static void ErrorImpl(const std::string& message);
	static void TraceImpl(const std::string& message);
	static void WarnImpl(const std::string& message);
	static void CriticalImpl(const std::string& message);
	static void DebugImpl(const std::string& message);

};