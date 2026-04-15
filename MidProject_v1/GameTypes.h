#pragma once

namespace gomoku
{
	enum class Stone
	{
		Empty = 0,
		Black = 1,
		White = 2
	};

	inline Stone Opponent(Stone stone)
	{
		return stone == Stone::Black ? Stone::White : Stone::Black;
	}

	inline const char* StoneName(Stone stone)
	{
		switch (stone)
		{
		case Stone::Black: return "Black";
		case Stone::White: return "White";
		default: return "None";
		}
	}

	struct Move
	{
		int row{};
		int col{};
		Stone stone{ Stone::Empty };
	};
}
