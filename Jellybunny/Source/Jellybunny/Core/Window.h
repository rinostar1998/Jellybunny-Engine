#pragma once
#include "jbpch.h"
#include "Jellybunny/Core/Core.h"
#include "Jellybunny/Events/Event.h"

namespace Jellybunny
{
	struct WindowSpecification
	{
		std::string name;
		uint32_t width;
		uint32_t height;

		WindowSpecification(const std::string& Name = "Jellybunny Game Engine", uint32_t Width = 1280, uint32_t Height = 720)
			: name(Name), width(Width), height(Height) {}
	};

	class Window
	{
	public:
		using EventCallbackFunction = std::function<void(Event&)>;
		virtual ~Window() {}
		virtual void OnUpdate() = 0;
		virtual uint32_t GetWidth() const = 0;
		virtual uint32_t GetHeight() const = 0;
		virtual bool GetVSync() const = 0;
		virtual void SetVSync(bool enabled) = 0;

		virtual void* GetNativeWindow() const = 0;

		virtual void SetEventCallback(const EventCallbackFunction& e) = 0;
		static Scope<Window> Create(const WindowSpecification& spec = WindowSpecification());
	};
}