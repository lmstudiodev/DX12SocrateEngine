#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string>
#include <string_view>
#include <source_location>

namespace SOCRATE
{
#ifndef LOGCOLORS_H
#define LOGCOLORS_H
#define LOG_BLACK 0
#define LOG_BLUE 1
#define LOG_GREEN 2
#define LOG_ACQUA 3
#define LOG_RED 4
#define LOG_PURPLE 5
#define LOG_YELLOW 6
#define LOG_WHITE 7
#define LOG_GRAY 8
#define LOG_LIGHT_BLUE 9
#define LOG_LIGHT_GREEN 10
#define LOG_LIGHT_ACQUA 11
#define LOG_LIGHT_RED 12
#define LOG_LIGHT_PURPLE 13
#define LOG_LIGHT_YELLOW 14
#define LOG_BRIGHT_WHITE 15

#define SC_LOG(x) Logger::Log(x);
#define SC_LOG_INFO(x) Logger::Info(x);
#define SC_LOG_ERROR(x) Logger::Error(x);
#define SC_D3D12_INFO(x) Logger::D3D12Info(x);
#define SC_D3D12_ERROR(x) Logger::D3D12Error(x);
#define SC_D3D12_WARNING(x) Logger::D3D12Warning(x);
#define SC_D3D12_ADAPTER_INFO(x) Logger::D3D12AdapterInfo(x);
#endif

	class Logger
	{
	private:
		static std::string CurrentDate();

	public:
		Logger();
		~Logger() = default;

		static void Log(const std::string_view message);
		static void Info(const std::string_view message);
		static void Error(const std::string_view message, std::source_location location = std::source_location::current());
		static void D3D12Info(const std::string_view message);
		static void D3D12Error(const std::string_view message, std::source_location location = std::source_location::current());
		static void D3D12Warning(const std::string_view message);
		static void D3D12AdapterInfo(const std::string_view message);
	};
}


