#pragma once

#ifdef JB_PLATFORM_WINDOWS

extern Jellybunny::Application* Jellybunny::CreateApplication();

void main(int argc, char** argv)
{
	auto app = Jellybunny::CreateApplication();
	app->Run();
	delete app;
}

#endif