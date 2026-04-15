#pragma once

#include "GameTypes.h"

#include <array>
#include <utility>

namespace gomoku
{
	class Board
	{
	public:
		static constexpr int Size = 15;

		Board();

		void Clear();
		bool InBounds(int row, int col) const;
		Stone At(int row, int col) const;
		bool Place(int row, int col, Stone stone);
		void Remove(int row, int col);
		bool CheckWin(int row, int col) const;
		bool IsFull() const;

	private:
		int CountDirection(int row, int col, int dr, int dc, Stone stone) const;

		std::array<std::array<Stone, Size>, Size> grid_{};
	};
}
