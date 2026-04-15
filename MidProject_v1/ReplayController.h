#pragma once

#include "GameTypes.h"

#include <optional>
#include <vector>

namespace gomoku
{
	class ReplayController
	{
	public:
		void Start(const std::vector<Move>& history);
		void Stop();
		bool IsActive() const;
		void ResetProgress();
		std::optional<Move> Update(float deltaSeconds);

	private:
		std::vector<Move> history_{};
		size_t cursor_{ 0 };
		float elapsed_{ 0.0f };
		float intervalSeconds_{ 0.3f };
		bool active_{ false };
	};
}
