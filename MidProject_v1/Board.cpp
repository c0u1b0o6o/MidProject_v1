#include "Board.h"

#include <array>

namespace gomoku
{
	Board::Board()
	{
		Clear();
	}

	/**
	 * Clear board with fill all empty stones.
	 *
	 */
	void Board::Clear()
	{
		for (auto& row : grid_)
		{
			row.fill(Stone::Empty);
		}
	}

	/**
	 * Check if the given row and column are within the board bounds.
	 *
	 * \param row The row index to check
	 * \param col The column index to check
	 * \return True if the position is within bounds, false otherwise
	 */
	bool Board::InBounds(int row, int col) const
	{
		return row >= 0 && row < Size && col >= 0 && col < Size;
	}

	/**
	 * Get what it is at the given row and column, if out of bounds, return empty.
	 *
	 * \param row
	 * \param col
	 * \return Stone type
	 */
	Stone Board::At(int row, int col) const
	{
		if (!InBounds(row, col))
		{
			return Stone::Empty;
		}
		return grid_[row][col];
	}

	/**
	 * Try to place a stone on the board at the specified row and column.
	 *
	 * \param row
	 * \param col
	 * \param stone
	 * \return True if the stone was successfully placed, false otherwise
	 */
	bool Board::Place(int row, int col, Stone stone)
	{
		// if place the stone out of board, kill it with false
		if (!InBounds(row, col) || stone == Stone::Empty || grid_[row][col] != Stone::Empty)
		{
			return false;
		}
		grid_[row][col] = stone;
		return true;
	}

	/**
	 * Remove the stone at the specified row and column, set it to empty.
	 *
	 * \param row
	 * \param col
	 */
	void Board::Remove(int row, int col)
	{
		if (InBounds(row, col))
		{
			grid_[row][col] = Stone::Empty;
		}
	}

	/**
	 * Count the consecutive stones in a specific direction (dr, dc)
	 * When player place a stone, check direction
	 *
	 * \param row where the user just placed the stone
	 * \param col where the user just placed the stone
	 * \param dr direction row delta, can be -1, 0, or 1
	 * \param dc direction column delta, can be -1, 0, or 1
	 * \param stone the stone type to count, usually the current player's stone
	 * \return
	 */
	int Board::CountDirection(int row, int col, int dr, int dc, Stone stone) const
	{
		int count = 0;
		int r = row + dr;
		int c = col + dc;

		// []->> like this, count how many same stone in this direction until out of bounds or not the same stone
		while (InBounds(r, c) && At(r, c) == stone)
		{
			++count;
			r += dr;
			c += dc;
		}

		return count;
	}

	/**
	 * Use checkDirection to check all 4 directions
	 *
	 * \param row
	 * \param col
	 * \return is ts move win the game or not
	 */
	bool Board::CheckWin(int row, int col) const
	{
		const Stone center = At(row, col);
		if (center == Stone::Empty)
		{
			return false;
		}

		const std::array<std::pair<int, int>, 4> directions{ {
			{1, 0}, // right
			{0, 1}, // down
			{1, 1}, // down-right diagonal
			{1, -1} // down-left diagonal
		} };

		for (const auto& direction : directions)
		{
			const int dr = direction.first;
			const int dc = direction.second;

			// direction + reverse direction to check the line
			const int count = 1 + CountDirection(row, col, dr, dc, center) + CountDirection(row, col, -dr, -dc, center);
			if (count >= 5) // win game
			{
				return true;
			}
		}

		return false;
	}

	/**
	 * Is the board full, no empty cell, it's a draw if no one wins.
	 *
	 * \return
	 */
	bool Board::IsFull() const
	{
		for (int row = 0; row < Size; ++row)
		{
			for (int col = 0; col < Size; ++col)
			{
				if (At(row, col) == Stone::Empty)
				{
					return false;
				}
			}
		}
		return true;
	}
}
