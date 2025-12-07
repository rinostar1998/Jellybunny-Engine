#include "jbpch.h"
#include "Application.h"
#include "Jellybunny/Events/Event.h"
#include "Jellybunny/Events/ApplicationEvent.h"
#include "Jellybunny/Core/Input.h"
#include "Jellybunny/Math/Math.h"

namespace Jellybunny
{
	Application* Application::s_Instance;

	Application::Application()
	{
		JB_CORE_ASS(!s_Instance, "Instance is already made!");
		s_Instance = this;

		m_Window = Window::Create();
		m_Window->SetEventCallback(JB_BIND_EVENT_FN(Application::OnEvent));
		m_ImGuiLayer = CreateRef<ImGuiLayer>();
	}

	Application::~Application()
	{
	}
	
	void Application::PushLayer(Layer* layer)
	{
		m_LayerStack.PushLayer(layer);
		layer->OnAttach();
	}

	void Application::PushOverlay(Layer* layer)
	{
		m_LayerStack.PushOverlay(layer);
		layer->OnAttach();
	}
	
	void Application::OnEvent(Event& e)
	{
		EventDispatcher dispatcher(e);
		dispatcher.Dispatch<WindowCloseEvent>(JB_BIND_EVENT_FN(OnWindowClosed));
		dispatcher.Dispatch<WindowResizeEvent>(JB_BIND_EVENT_FN(OnWindowResize));

		for (auto it = m_LayerStack.end(); it != m_LayerStack.begin(); )
		{
			(*--it)->OnEvent(e);
			if (e.Handled)
				break;
		}
	}

	bool Application::OnWindowClosed(WindowCloseEvent& e)
	{
		m_isRunning = false;
		return true;
	}

	bool Application::OnWindowResize(WindowResizeEvent& e)
	{
		if (e.GetWidth() == 0 || e.GetHeight() == 0) { m_isMinimized = true;  return false; }
		m_isMinimized = false;
		//Renderer::OnWindowResize(e.GetWidth(), e.GetHeight());
		return false;
	}

	void Application::Run()
	{
		while (m_isRunning)
		{
			glClearColor(1, 0, 0, 0);
			glClear(GL_COLOR_BUFFER_BIT);

			m_ImGuiLayer->Begin();
			for (Layer* layer : m_LayerStack)
			{
				layer->OnUpdate({});
				layer->OnImGuiRender();
			}
			m_ImGuiLayer->End();
			m_Window->OnUpdate();
		}
	}
}