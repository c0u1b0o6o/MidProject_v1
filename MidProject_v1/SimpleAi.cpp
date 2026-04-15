#include "SimpleAi.h"
#include "SimpleAi.h"

#include <array>
#include <vector>
#include <algorithm>

namespace gomoku
{
	namespace
	{
		/**
		 * It's Board::CountDirection but for AI evaluation.
		 * It's the same
		 *
		 * \param board
		 * \param row
		 * \param col
		 * \param dr
		 * \param dc
		 * \param stone
		 * \return
		 */
		int CountDirection(const Board& board, int row, int col, int dr, int dc, Stone stone)
		{
			int count = 0;
			int r = row + dr;
			int c = col + dc;

			while (board.InBounds(r, c) && board.At(r, c) == stone)
			{
				++count;
				r += dr;
				c += dc;
			}

			return count;
		}
	}

	/**
	 * AI Move Choose Algoirhm:
	 * 4 stone > 3 stone > 2 stone > 1 stone > 0 stone
	 *
	 * \param board
	 * \return
	 */
	std::optional<std::pair<int, int>> SimpleAi::ChooseMove(const Board& board) const
	{
		// 1. Let ai be white
		Stone aiStone = Stone::White;
		Stone opponentStone = Stone::Black;

		// 2-1. If center is empty, AI take it first.
		const int center = Board::Size / 2;
		if (board.At(center, center) == Stone::Empty) {
			return std::make_pair(center, center);
		}

		// 2-2. Or check 4 directions for each empty cell, count how many continuous stones for both AI and opponent, and give score based on that. 
		const std::array<std::pair<int, int>, 4> directions = { { {1,0}, {0,1}, {1,1}, {1,-1} } };

		// 3. Grade System Lambda.
		auto evaluatePosition = [&](int row, int col, Stone stone) {
			int score = 0;
			for (auto& d : directions) {
				// get how many continuous stones in ts direction + revserse direction.
				int count = 1 + CountDirection(board, row, col, d.first, d.second, stone)
					+ CountDirection(board, row, col, -d.first, -d.second, stone);

				// 5 is 100k, 4 is 10k, 3 is 1k, 2 is 100, other is 10
				if (count >= 5) score += 100000; // 直接勝利
				else if (count == 4) score += 10000;
				else if (count == 3) score += 1000;
				else if (count == 2) score += 100;
				else score += 10;
			}
			return score;
			};

		// 4. For each empty cell, grade them a score by evaluatePosition
		struct MoveScore {
			int row, col, score;
		};
		std::vector<MoveScore> candidates;

		// Loop for all empty cell and grade them.
		for (int row = 0; row < Board::Size; ++row) {
			for (int col = 0; col < Board::Size; ++col) {
				if (board.At(row, col) == Stone::Empty) {
					// myScore: AI attack score, oppScore: opponent attack score, totalScore: combined score for this position
					int myScore = evaluatePosition(row, col, aiStone);
					int oppScore = evaluatePosition(row, col, opponentStone);

					// So that AI will consider both of White n black score.
					int totalScore = myScore + oppScore;

					// push back all the graded cell
					candidates.push_back({ row, col, totalScore });
				}
			}
		}

		// If there is no candidate, return nullopt
		if (candidates.empty()) return std::nullopt;

		// 4. Sort it get the highest score position
		std::sort(candidates.begin(), candidates.end(), [](const MoveScore& a, const MoveScore& b) {
			return a.score > b.score;
			});

		// 5. Random choose the highest score positions
		int bestScore = candidates[0].score;
		std::vector<std::pair<int, int>> bestMoves;
		for (const auto& move : candidates) {
			if (move.score >= bestScore * 0.9) { // add 10% tolerance to make ai more random
				bestMoves.push_back({ move.row, move.col });
			}
			else {
				break;
			}
		}

		return bestMoves[rand() % bestMoves.size()];
	}
}