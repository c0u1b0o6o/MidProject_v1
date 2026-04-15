#pragma once

#include "Board.h"

#include <optional>
#include <random>

namespace gomoku
{
	class SimpleAi
	{
	public:
		std::optional<std::pair<int, int>> ChooseMove(const Board& board) const;
	};
}
