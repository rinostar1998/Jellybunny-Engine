#pragma once

#include <stdio.h>
#include <iostream>
#include <sstream>
#include <functional>

#ifdef JB_PLATFORM_WINDOWS
	#define JB_DEBUGBREAK() __debugbreak()
#else
	#error Jellybunny only supports windows!
#endif

#define BIT(x) (1 << x)
#define JB_BIND_EVENT_FN(fn) [this](auto&& ...args) -> decltype(auto){ return this->fn(std::forward<decltype(args)>(args)...); }

#define JB_EXPAND_MACRO(x) x
#define JB_STRINGIFY_MACRO(x) #x

#ifdef JB_DEBUG
#define JB_ENABLE_ASSERTS
#endif

#ifndef JB_DIST
#define JB_ENABLE_VERIFY
#endif

#ifdef JB_ENABLE_ASSERTS
	#define JB_CORE_ASS(check, msg) if(!check) { JB_CORE_ERR((std::string("The ASSertion was triggered!!! : ") + std::string(msg)).c_str()), JB_DEBUGBREAK(); }
#else
	#define JB_CORE_ASS(check, msg)
#endif

#ifdef JB_ENABLE_VERIFY
	#define JB_CORE_VER(check, msg) if(!check) { JB_CORE_FAT((std::string("Invalid!!! We're all gonna die!!! : ") + std::string(msg)).c_str()), JB_DEBUGBREAK(); }
#else
	#define JB_CORE_VER(check, msg)
#endif

namespace Jellybunny
{
	template<typename T>
	using Scope = std::unique_ptr<T>;
	template<typename T, typename ... Args>
	constexpr Scope<T> CreateScope(Args&& ... args)
	{
		return std::make_unique<T>(std::forward<Args>(args)...);
	}

	template<typename T>
	using Ref = std::shared_ptr<T>;
	template<typename T, typename ... Args>
	constexpr Ref<T> CreateRef(Args&& ... args)
	{
		return std::make_shared<T>(std::forward<Args>(args)...);
	}
}