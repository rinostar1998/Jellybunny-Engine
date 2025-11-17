#pragma once
#include "Core.h"

namespace Jellybunny
{
	class Application
	{
	public:
		Application();
		virtual ~Application();

		void Run();
	};
	
	// Define in client
	Application* CreateApplication();
}