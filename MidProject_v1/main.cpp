#include <SFML/Graphics.hpp>
#include "Tests.h"
#include "UiApp.h"

#include <string>

int main(int argc, char* argv[])
{
	if (argc > 1)
	{
		const std::string testArg = argv[1];
		if (testArg == "--test")
		{
			return gomoku::RunAllTests();
		}
	}

	gomoku::UiApp app;
	return app.Run();
}
