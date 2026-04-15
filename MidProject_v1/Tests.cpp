#include "Tests.h"

#include "Game.h"
#include "Persistence.h"

#include <iostream>
#include <string>
#include <vector>

namespace gomoku
{
	namespace
	{
		struct TestContext
		{
			int passed{ 0 };
			int failed{ 0 };
		};

		void Check(TestContext& context, bool condition, const std::string& name)
		{
			if (condition)
			{
				++context.passed;
				std::cout << "[PASS] " << name << '\n';
			}
			else
			{
				++context.failed;
				std::cout << "[FAIL] " << name << '\n';
			}
		}
	}

	int RunAllTests()
	{
		TestContext context;

		{
			Game game;
			Check(context, game.TryPlace(7, 7), "Can place first stone");
			Check(context, !game.TryPlace(7, 7), "Cannot place on occupied cell");
		}

		{
			Game game;
			game.TryPlace(7, 7);
			game.TryPlace(0, 0);
			game.TryPlace(7, 8);
			game.TryPlace(1, 0);
			game.TryPlace(7, 9);
			game.TryPlace(2, 0);
			game.TryPlace(7, 10);
			game.TryPlace(3, 0);
			game.TryPlace(7, 11);
			Check(context, game.IsGameOver(), "Game over after five in a row");
			Check(context, game.GetWinner() == Stone::Black, "Winner is black in horizontal test");
		}

		{
			Game game;
			game.TryPlace(7, 7);
			game.TryPlace(6, 7);
			Check(context, game.Undo(), "Undo enabled works");
			Check(context, game.GetBoard().At(6, 7) == Stone::Empty, "Undo removes latest move");
			game.SetUndoEnabled(false);
			Check(context, !game.Undo(), "Undo disabled blocks operation");
		}

		{
			Game game;
			game.SetTimerEnabled(true);
			game.UpdateTimer(20.0f);
			Check(context, game.IsGameOver(), "Timeout ends game");
			Check(context, game.GetWinner() == Stone::White, "Timeout gives win to opponent");
		}

		{
			Game game;
			game.TryPlace(7, 7);
			game.TryPlace(7, 8);
			game.TryPlace(7, 9);
			const bool saved = Persistence::SaveToFile("unit_test_save.txt", game.ExportSnapshot());
			Check(context, saved, "Save snapshot");

			GameSnapshot loaded;
			const bool loadOk = Persistence::LoadFromFile("unit_test_save.txt", loaded);
			Check(context, loadOk, "Load snapshot");
			Check(context, loadOk && loaded.history.size() == 3, "Loaded move count matches");

			Game resumed;
			const bool importOk = loadOk && resumed.ImportSnapshot(loaded);
			Check(context, importOk, "Import loaded snapshot");
			Check(context, importOk && !resumed.IsGameOver(), "Loaded non-winning game is not game over");
			Check(context, importOk && resumed.Undo(), "Can undo after load");
			Check(context, importOk && resumed.GetHistory().size() == 2, "Undo after load updates history");
		}

		{
			Game game;
			std::vector<std::pair<int, int>> test1{
				{7, 7}, {0, 0}, {7, 8}, {1, 0}, {7, 9}, {2, 0}, {7, 10}, {3, 0}, {7, 11}
			};
			Check(context, game.RunScript(test1, "Test1"), "Script Test1 runs");
			Check(context, game.IsGameOver(), "Script Test1 reaches game over");
		}

		std::cout << "\nSummary: " << context.passed << " passed, " << context.failed << " failed\n";
		return context.failed == 0 ? 0 : 1;
	}
}
