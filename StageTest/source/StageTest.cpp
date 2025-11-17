#include <Jellybunny.h>

class StageTest : public Jellybunny::Application
{
public:
	StageTest()
	{

	}
	~StageTest()
	{

	}
};

Jellybunny::Application* Jellybunny::CreateApplication()
{
	return new StageTest();
}