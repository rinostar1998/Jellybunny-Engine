#include "jbpch.h"
#include "Log.h"

#include <chrono>

namespace Jellybunny
{
	HANDLE Logger::s_console;

	Ref<Logger> Log::s_CoreLogger;
	Ref<Logger> Log::s_ClientLogger;

	void Log::Init()
	{
		Logger::SetConsoleContext(GetStdHandle(STD_OUTPUT_HANDLE));
		s_CoreLogger = CreateRef<Logger>();
		s_CoreLogger->SetName("Core");
		s_ClientLogger = CreateRef<Logger>();
		s_ClientLogger->SetName("App");
	}

	std::string Logger::GetTimeStampString()
	{
		typedef std::chrono::duration<int, std::ratio_multiply<std::chrono::hours::period, std::ratio<24> >::type> days;
		std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
		std::chrono::system_clock::duration tp = now.time_since_epoch();
		days d = std::chrono::duration_cast<days>(tp);
		tp -= d;
		std::chrono::hours h = std::chrono::duration_cast<std::chrono::hours>(tp);
		tp -= h;
		std::chrono::minutes m = std::chrono::duration_cast<std::chrono::minutes>(tp);
		tp -= m;
		std::chrono::seconds s = std::chrono::duration_cast<std::chrono::seconds>(tp);
		tp -= s;

		time_t tt = std::chrono::system_clock::to_time_t(now);
		tm utc_tm;
		gmtime_s(&utc_tm, &tt);
		std::time_t t = std::mktime(&utc_tm);
		std::tm local = *std::localtime(&t);
		return
		(
			std::to_string(utc_tm.tm_year + 1900) + '/' + 
			std::to_string(utc_tm.tm_mon + 1) + '/' +
			std::to_string(utc_tm.tm_mday) + " [" +
			std::to_string(local.tm_hour) + " : " +
			std::to_string(local.tm_min) + " : " +
			std::to_string(local.tm_sec) + "]"
		).c_str();
	}

	void Logger::PrintInfo(const char* data)
	{
		// 15 = white
		PrintText(data, 15);
	}

	void Logger::PrintWarn(const char* data)
	{
		// 14 = yellow
		PrintText(data, 14);
	}

	void Logger::PrintErr(const char* data)
	{
		// 12 = red
		PrintText(data, 12);
	}

	void Logger::PrintFat(const char* data)
	{
		// 13 = pink
		PrintText(data, 13);
	}

	void Logger::PrintTrac(const char* data)
	{
		// 10 = green
		PrintText(data, 10);
	}

	void Logger::PrintText(const char* text, int color)
	{
		SetConsoleTextAttribute(s_console, color);
		std::string Timestamp = GetTimeStampString();
		std::cout << m_name << " " << Timestamp << " : " << text << '\n';
	}
}