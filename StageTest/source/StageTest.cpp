#include <Jellybunny.h>

class TestLayer : public Jellybunny::Layer
{
public:
	TestLayer() : Layer("Test") {}

	void OnUpdate()
	{

	}

	void OnEvent()
	{

	}
};


class StageTest : public Jellybunny::Application
{
public:
	StageTest()
	{
		Jellybunny::mat4 proj = Jellybunny::Math::MakePerspective(90.0f, 1.77f, 0.1f, 100.0f);
		Jellybunny:JB_IFO(proj);
		PushLayer(new TestLayer());
		PushOverlay(new Jellybunny::ImGuiLayer());
	}

	~StageTest()
	{

	}
};

Jellybunny::Application* Jellybunny::CreateApplication()
{
	return new StageTest();
}