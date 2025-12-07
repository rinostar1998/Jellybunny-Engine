#pragma once
#include "Core.h"
#include "Log.h"
#include "Window.h"
#include "LayerStack.h"

#include "Jellybunny/Events/Event.h"
#include "Jellybunny/Events/ApplicationEvent.h"
#include "Jellybunny/UI/ImGui/ImguiLayer.h"

#include <glad/glad.h>

namespace Jellybunny
{
	class Application
	{
	public:
		Application();
		virtual ~Application();

		void OnEvent(Event& e);
		void PushLayer(Layer* layer);
		void PushOverlay(Layer* layer);

		void Run();

		inline Ref<Window> GetWindow() { return m_Window; }
		inline static Application* Get() { return s_Instance; }
	private:
		bool OnWindowClosed(WindowCloseEvent& e);
		bool OnWindowResize(WindowResizeEvent& e);
	private:
		Ref<Window> m_Window;
		Ref<ImGuiLayer> m_ImGuiLayer;
		LayerStack m_LayerStack;
	private:
		static Application* s_Instance;
		bool m_isRunning = true;
		bool m_isMinimized = false;
	};
	
	// Define in client
	Application* CreateApplication();
}