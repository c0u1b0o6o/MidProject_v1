#pragma once

#include "Board.h"

#include <string>
#include <vector>

namespace gomoku
{
	struct GameSnapshot
	{
		Stone current{ Stone::Black };
		bool undoEnabled{ true };
		bool timerEnabled{ false };
		bool aiEnabled{ false };
		std::vector<Move> history;
	};

	class Game
	{
	public:
		Game();

		void Reset();
		bool TryPlace(int row, int col);
		bool Undo();
		void UpdateTimer(float dtSeconds);
		bool RunScript(const std::vector<std::pair<int, int>>& moves, const std::string& scriptName);

		GameSnapshot ExportSnapshot() const;
		bool ImportSnapshot(const GameSnapshot& snapshot);

		const Board& GetBoard() const;
		const std::vector<Move>& GetHistory() const;

		Stone GetCurrentPlayer() const;
		Stone GetWinner() const;
		bool IsGameOver() const;
		const std::string& GetStatus() const;

		bool IsUndoEnabled() const;
		bool IsTimerEnabled() const;
		bool IsAiEnabled() const;
		void SetUndoEnabled(bool enabled);
		void SetTimerEnabled(bool enabled);
		void SetAiEnabled(bool enabled);

		float GetRemainingSeconds() const;
		float GetTurnLimitSeconds() const;

	private:
		void RebuildFromHistory();

		Board board_{};
		std::vector<Move> history_{};
		Stone currentPlayer_{ Stone::Black };
		Stone winner_{ Stone::Empty };
		bool gameOver_{ false };

		bool undoEnabled_{ true };
		bool timerEnabled_{ false };
		bool aiEnabled_{ false };

		float turnLimitSeconds_{ 15.0f };
		float remainingSeconds_{ 15.0f };
		std::string status_{ "Black to move" };
	};
}
