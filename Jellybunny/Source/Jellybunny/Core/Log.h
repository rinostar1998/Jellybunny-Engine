#pragma once
#include "Core.h"

#include <windows.h>
#include <string>

namespace Jellybunny
{
	class Logger
	{
	public:
		void PrintTrac(const char* data);
		void PrintInfo(const char* data);
		void PrintWarn(const char* data);
		void PrintErr(const char* data);
		void PrintFat(const char* data);
		void SetName(std::string name) { m_name = name; }
		std::string GetName() { return m_name; }

		static void SetConsoleContext(HANDLE console) { s_console = console; }
		static HANDLE GetConsoleContext(HANDLE console) { return s_console; }
	private:
		std::string GetTimeStampString();
		void PrintText(const char* text, int color);\

		static HANDLE s_console;
		std::string m_name;
	};

	class Log
	{
	public:
		static void Init();
		inline static Ref<Logger>& GetCoreLogger() { return s_CoreLogger; }
		inline static Ref<Logger>& GetClientLogger() { return s_ClientLogger; }
	private:
		static Ref<Logger> s_CoreLogger;
		static Ref<Logger> s_ClientLogger;
	};
}

#define JB_CORE_TRC(...) ::Jellybunny::Log::GetCoreLogger()->PrintTrac(std::string(__VA_ARGS__).c_str())
#define JB_CORE_IFO(...) ::Jellybunny::Log::GetCoreLogger()->PrintInfo(std::string(__VA_ARGS__).c_str())
#define JB_CORE_WAR(...) ::Jellybunny::Log::GetCoreLogger()->PrintWarn(std::string(__VA_ARGS__).c_str())
#define JB_CORE_ERR(...) ::Jellybunny::Log::GetCoreLogger()->PrintErr(std::string(__VA_ARGS__).c_str())
#define JB_CORE_FAT(...) ::Jellybunny::Log::GetCoreLogger()->PrintFat(std::string(__VA_ARGS__).c_str())


#define JB_TRC(...) ::Jellybunny::Log::GetClientLogger()->PrintTrac(std::string(__VA_ARGS__).c_str())
#define JB_IFO(...) ::Jellybunny::Log::GetClientLogger()->PrintInfo(std::string(__VA_ARGS__).c_str())
#define JB_WAR(...) ::Jellybunny::Log::GetClientLogger()->PrintWarn(std::string(__VA_ARGS__).c_str())
#define JB_ERR(...) ::Jellybunny::Log::GetClientLogger()->PrintErr(std::string(__VA_ARGS__).c_str())
#define JB_FAT(...) ::Jellybunny::Log::GetClientLogger()->PrintFat(std::string(__VA_ARGS__).c_str())