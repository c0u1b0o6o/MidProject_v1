#include "Game.h"

namespace gomoku
{
	Game::Game()
	{
		Reset();
	}

	/**
	 * When we start a new game, reset all the game state variables to their initial values.
	 *
	 */
	void Game::Reset()
	{
		board_.Clear();
		history_.clear();
		currentPlayer_ = Stone::Black;
		winner_ = Stone::Empty;
		gameOver_ = false;
		remainingSeconds_ = turnLimitSeconds_;
		status_ = "Black to move";
	}

	/**
	 * Try to place a stone on the board at the specified row and column.
	 *
	 * \param row The row index where the stone should be placed
	 * \param col The column index where the stone should be placed
	 * \return True if the stone was successfully placed, false otherwise
	 */
	bool Game::TryPlace(int row, int col)
	{
		if (gameOver_)
		{
			status_ = "Game is over";
			return false;
		}

		// Check if the position is within the board bounds
		if (!board_.InBounds(row, col))
		{
			status_ = "Out of board";
			return false;
		}

		// If the cell is not empty, we cannot place a stone there
		if (!board_.Place(row, col, currentPlayer_))
		{
			status_ = "Invalid move: occupied";
			return false;
		}

		// Record the move in history if placement is successful
		history_.push_back(Move{ row, col, currentPlayer_ });

		// After the place, check if the current player wins or if the board is full
		// Determine the status
		if (board_.CheckWin(row, col))
		{
			gameOver_ = true;
			winner_ = currentPlayer_;
			status_ = std::string(StoneName(winner_)) + " wins";
		}
		else if (board_.IsFull()) // draw
		{
			gameOver_ = true;
			winner_ = Stone::Empty;
			status_ = "Draw";
		}
		else
		{
			currentPlayer_ = Opponent(currentPlayer_); // switch turns
			status_ = std::string(StoneName(currentPlayer_)) + " to move";
		}

		remainingSeconds_ = turnLimitSeconds_;
		return true;
	}
	/**
	 * Undo the last move if undo is enabled and there is a move to undo.
	 *
	 * \return True if the undo was successful, false otherwise
	 */
	bool Game::Undo()
	{
		// If undo is disabled, we cannot perform undo operation
		if (!undoEnabled_)
		{
			status_ = "Undo disabled";
			return false;
		}
		if (history_.empty())
		{
			status_ = "No move to undo";
			return false;
		}

		// clear the last history move and rebuild the board state from the remaining history
		history_.pop_back();
		RebuildFromHistory();
		status_ = std::string(StoneName(currentPlayer_)) + " to move";
		remainingSeconds_ = turnLimitSeconds_; // reset timer after undo
		return true;
	}

	/**
	 * Upate the game timer based on the elapsed time in seconds. If the timer is enabled and the game is not over, it will count down the remaining seconds for the current player's turn. If the remaining seconds reach zero, the game will end and the opponent will be declared the winner due to timeout.
	 *
	 * \param dtSeconds
	 */
	void Game::UpdateTimer(float dtSeconds)
	{
		if (!timerEnabled_ || gameOver_)
		{
			return;
		}

		remainingSeconds_ -= dtSeconds;
		if (remainingSeconds_ <= 0.0f) // if remain time is up, game over and let the winner be the opponent
		{
			remainingSeconds_ = 0.0f;
			gameOver_ = true;
			winner_ = Opponent(currentPlayer_);
			status_ = std::string(StoneName(currentPlayer_)) + " timeout, " + StoneName(winner_) + " wins";
		}
	}

	//HACK: Test case run script
	/**
	 * Run test case script, move is record by vector, use for loop to place stone
	 *
	 * \param moves
	 * \param scriptName
	 * \return
	 */
	bool Game::RunScript(const std::vector<std::pair<int, int>>& moves, const std::string& scriptName)
	{
		Reset();

		for (const auto& step : moves)
		{
			if (!TryPlace(step.first, step.second))
			{
				status_ = scriptName + " failed";
				return false;
			}

			if (gameOver_)
			{
				status_ = scriptName + " passed: " + status_;
				return true;
			}
		}

		status_ = scriptName + " finished";
		return true;
	}

	/**
	 * Export the current game state into a GameSnapshot struct, which includes the current player, undo/timer/ai enabled status and the move history. This snapshot can be used for saving/loading game state or for replaying a game.
	 *
	 * \return The current game state as a GameSnapshot struct
	 */
	GameSnapshot Game::ExportSnapshot() const
	{
		GameSnapshot snapshot;
		snapshot.current = currentPlayer_;
		snapshot.undoEnabled = undoEnabled_;
		snapshot.timerEnabled = timerEnabled_;
		snapshot.aiEnabled = aiEnabled_;
		snapshot.history = history_;
		return snapshot;
	}

	/**
	 * Import a game state from a GameSnapshot struct, restoring the current player, undo/timer/ai enabled status and move history. After importing, it will rebuild the board state from the move history and update the game status accordingly.
	 *
	 * \param snapshot The GameSnapshot struct containing the game state to import
	 * \return is import successful, currently always return true since we assume the snapshot is valid, but in a more robust implementation we can add validation checks and return false if the snapshot is invalid
	 */
	bool Game::ImportSnapshot(const GameSnapshot& snapshot)
	{
		history_ = snapshot.history;
		undoEnabled_ = snapshot.undoEnabled;
		timerEnabled_ = snapshot.timerEnabled;
		aiEnabled_ = snapshot.aiEnabled;

		RebuildFromHistory(); // rebuild the board state, winner and game over status based on the move history					

		currentPlayer_ = snapshot.current;
		remainingSeconds_ = turnLimitSeconds_;

		if (gameOver_) // if the imported game is already over, set the status to show the winner or draw
		{
			status_ = winner_ == Stone::Empty ? "Draw" : std::string(StoneName(winner_)) + " wins";
		}
		else
		{
			status_ = std::string(StoneName(currentPlayer_)) + " to move";
		}
		return true;
	}

	// getters
	const Board& Game::GetBoard() const
	{
		return board_;
	}

	const std::vector<Move>& Game::GetHistory() const
	{
		return history_;
	}

	Stone Game::GetCurrentPlayer() const
	{
		return currentPlayer_;
	}

	Stone Game::GetWinner() const
	{
		return winner_;
	}

	bool Game::IsGameOver() const
	{
		return gameOver_;
	}

	const std::string& Game::GetStatus() const
	{
		return status_;
	}

	bool Game::IsUndoEnabled() const
	{
		return undoEnabled_;
	}

	bool Game::IsTimerEnabled() const
	{
		return timerEnabled_;
	}

	bool Game::IsAiEnabled() const
	{
		return aiEnabled_;
	}

	// setters
	void Game::SetUndoEnabled(bool enabled)
	{
		undoEnabled_ = enabled;
	}

	void Game::SetTimerEnabled(bool enabled)
	{
		timerEnabled_ = enabled;
		remainingSeconds_ = turnLimitSeconds_;
	}

	void Game::SetAiEnabled(bool enabled)
	{
		aiEnabled_ = enabled;
	}

	// timer getters
	float Game::GetRemainingSeconds() const
	{
		return remainingSeconds_;
	}

	// turn limit getter
	float Game::GetTurnLimitSeconds() const
	{
		return turnLimitSeconds_;
	}

	/**
	 * Rebuild the board state from the move history.
	 * This is useful after undoing a move or importing a game snapshot,
	 * where we need to reconstruct the board state based on the recorded moves in history.
	 * It will clear the board and replay all the moves in history to restore the current board state, winner and game over status.
	 *
	 */
	void Game::RebuildFromHistory()
	{
		board_.Clear();
		winner_ = Stone::Empty;
		gameOver_ = false;
		currentPlayer_ = Stone::Black;

		for (const auto& move : history_)
		{
			board_.Place(move.row, move.col, move.stone); // place the stone
			if (board_.CheckWin(move.row, move.col)) // win move set the winner and game over status, bit we want to maintain undo and replay feature, so dont break the loop.
			{
				winner_ = move.stone;
				gameOver_ = true;
			}
			currentPlayer_ = Opponent(move.stone);
		}
	}
}
