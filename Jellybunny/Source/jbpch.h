#pragma once


#ifdef JB_PLATFORM_WINDOWS
	#ifndef NOMINMAX
		#define NOMINMAX // See github.com/skypjack/entt/wiki/Frequently-Asked-Questions#warning-c4003-the-min-the-max-and-the-macro
	#include <Windows.h>
	#endif
#endif

#include <iostream>
#include <memory>
#include <utility>
#include <algorithm>
#include <functional>
#include <thread>
#include <future>
#include <mutex>

#include <string>
#include <sstream>
#include <array>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>

#include "Jellybunny/Core/Core.h"
#include "Jellybunny/Core/Log.h"

#ifdef JB_PLATFORM_WINDOWS
#include <Windows.h>
#endif