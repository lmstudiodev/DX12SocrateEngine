#include "pch.h"
#include "Logger.h"
#include <chrono>
#include <ctime>
#include <Windows.h>
#include <iostream>

namespace SOCRATE
{
	std::string Logger::CurrentDate()
	{
		std::time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());

		char output[100];
		std::strftime(output, sizeof(output), "%d/%m/%Y (%H:%M:%S)", std::localtime(&now));

		return output;
	}

	Logger::Logger()
	{
	}

	void Logger::Log(const std::string_view message)
	{
		HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
		SetConsoleTextAttribute(hConsole, LOG_ACQUA);
		std::cout << CurrentDate() << " ";
		SetConsoleTextAttribute(hConsole, LOG_YELLOW);

		std::cout << "SOCRATE LOG: " << message << "\n";

		SetConsoleTextAttribute(hConsole, LOG_WHITE);
	}

	void Logger::Info(const std::string_view message)
	{
		HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

		SetConsoleTextAttribute(hConsole, LOG_ACQUA);
		std::cout << CurrentDate() << " ";
		SetConsoleTextAttribute(hConsole, LOG_GREEN);
		std::cout << "SOCRATE INFO: " << message << "\n";

		SetConsoleTextAttribute(hConsole, LOG_WHITE);
	}

	void Logger::Error(const std::string_view message, std::source_location location)
	{
		HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

		SetConsoleTextAttribute(hConsole, LOG_ACQUA);
		std::cout << CurrentDate() << " ";
		SetConsoleTextAttribute(hConsole, LOG_RED);
		std::cout << "SOCRATE ERROR: " << message << " FILE: " << location.file_name() << " FUNC:" << location.function_name() << " LINE: " << location.line() << "\n";

		SetConsoleTextAttribute(hConsole, LOG_WHITE);
	}

	void Logger::D3D12Info(const std::string_view message)
	{
		HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

		SetConsoleTextAttribute(hConsole, LOG_ACQUA);
		std::cout << CurrentDate() << " ";
		SetConsoleTextAttribute(hConsole, LOG_YELLOW);
		std::cout << "D3D12 INFO: " << message << "\n";

		SetConsoleTextAttribute(hConsole, LOG_WHITE);
	}

	void Logger::D3D12Error(const std::string_view message, std::source_location location)
	{
		HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

		SetConsoleTextAttribute(hConsole, LOG_ACQUA);
		std::cout << CurrentDate() << " ";
		SetConsoleTextAttribute(hConsole, LOG_RED);
		std::cout << "D3D12 ERROR: " << message << " FILE: " << location.file_name() << " FUNC:" << location.function_name() << " LINE: " << location.line() << "\n";

		SetConsoleTextAttribute(hConsole, LOG_WHITE);
	}

	void Logger::D3D12Warning(const std::string_view message)
	{
		HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

		SetConsoleTextAttribute(hConsole, LOG_ACQUA);
		std::cout << CurrentDate() << " ";
		SetConsoleTextAttribute(hConsole, LOG_PURPLE);
		std::cout << "D3D12 INFO: " << message << "\n";

		SetConsoleTextAttribute(hConsole, LOG_WHITE);
	}

	void Logger::D3D12AdapterInfo(const std::string_view message)
	{
		HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

		SetConsoleTextAttribute(hConsole, LOG_ACQUA);
		std::cout << CurrentDate() << " ";
		SetConsoleTextAttribute(hConsole, LOG_LIGHT_YELLOW);
		std::cout << "D3D12 ADAPTER INFO: " << message << "\n";

		SetConsoleTextAttribute(hConsole, LOG_WHITE);
	}

}