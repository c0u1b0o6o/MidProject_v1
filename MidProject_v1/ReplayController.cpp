#include "ReplayController.h"

namespace gomoku
{
	/**
	 * Start the replay, init the history and reset the progress
	 *
	 * \param history
	 */
	void ReplayController::Start(const std::vector<Move>& history)
	{
		history_ = history;
		ResetProgress();
		active_ = !history_.empty(); // if the history is exist, start replay.
	}

	/**
	 * Pause the replay, active turn to false
	 *
	 */
	void ReplayController::Stop()
	{
		active_ = false;
	}

	/**
	 * Return whether the replay is currently active
	 *
	 * \return
	 */
	bool ReplayController::IsActive() const
	{
		return active_;
	}

	/**
	 * Reset the replay progress to 0
	 *
	 */
	void ReplayController::ResetProgress()
	{
		cursor_ = 0;
		elapsed_ = 0.0f;
	}

	/**
	 * Update the replay progress based on the elapsed time in seconds.
	 * So that we can replay the game move by move with a fixed time.
	 *
	 * \param deltaSeconds The elapsed time in seconds since the last update
	 * \return The next move in the replay, or std::nullopt if the replay is not active or has finished
	 */
	std::optional<Move> ReplayController::Update(float deltaSeconds)
	{
		if (!active_) // if the replay is not active, return nullopt
		{
			return std::nullopt;
		}

		elapsed_ += deltaSeconds;
		if (elapsed_ < intervalSeconds_) // if the next move time is not up, return nullptr
		{
			return std::nullopt;
		}

		elapsed_ = 0.0f;
		if (cursor_ >= history_.size())
		{
			active_ = false;
			return std::nullopt;
		}

		return history_[cursor_++];
	}
}
