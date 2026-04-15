#include "Persistence.h"

#include <fstream>

namespace gomoku
{
	/**
	 * Save the snapshot to a file in a simple text format. The format is as follows:
	 * - The first line contains the current player's stone type (0 for empty, 1 for black, 2 for white).
	 * - The second line contains three boolean values indicating whether undo, timer, and AI are enabled.
	 * - The third line contains the number of moves in the history.
	 * - Each subsequent line contains a move in the format: row column stone_type
	 *
	 * \param path The file path to save the snapshot
	 * \param snapshot The game snapshot to save
	 * \return True if the snapshot was successfully saved, false otherwise
	 */
	bool Persistence::SaveToFile(const std::string& path, const GameSnapshot& snapshot)
	{
		std::ofstream output(path);
		if (!output.is_open())
		{
			return false;
		}

		output << static_cast<int>(snapshot.current) << '\n';
		output << snapshot.undoEnabled << ' ' << snapshot.timerEnabled << ' ' << snapshot.aiEnabled << '\n';
		output << snapshot.history.size() << '\n';

		for (const auto& move : snapshot.history)
		{
			output << move.row << ' ' << move.col << ' ' << static_cast<int>(move.stone) << '\n';
		}

		return true;
	}

	/**
	 * Load the snapshot from a file
	 *
	 * \param path The file path to load the snapshot from
	 * \param snapshot The game snapshot to load the data into
	 * \return True if the snapshot was successfully loaded, false otherwise
	 */
	bool Persistence::LoadFromFile(const std::string& path, GameSnapshot& snapshot)
	{
		std::ifstream input(path);
		if (!input.is_open())
		{
			return false;
		}

		int current = 0;
		size_t moveCount = 0;
		if (!(input >> current)) // can't find the file, return false
		{
			return false;
		}
		if (!(input >> snapshot.undoEnabled >> snapshot.timerEnabled >> snapshot.aiEnabled)) // nothing in the file, return false
		{
			return false;
		}

		if (!(input >> moveCount)) // can't find the move count, return false
		{
			return false;
		}

		snapshot.current = static_cast<Stone>(current); // turn '0' '1' '2' into Stone enum
		snapshot.history.clear(); // clear the history before loading, then we will reserve the space for the new movements.
		snapshot.history.reserve(moveCount); // new move count

		for (size_t index = 0; index < moveCount; ++index)
		{
			int row = 0;
			int col = 0;

			int stone = 0;
			if (!(input >> row >> col >> stone))
			{
				return false;
			}
			snapshot.history.push_back(Move{ row, col, static_cast<Stone>(stone) }); // rebuid the history
		}

		return true;
	}
}
