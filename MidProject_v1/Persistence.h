#pragma once

#include "Game.h"

#include <string>

namespace gomoku
{
	class Persistence
	{
	public:
		static bool SaveToFile(const std::string& path, const GameSnapshot& snapshot);
		static bool LoadFromFile(const std::string& path, GameSnapshot& snapshot);
	};
}
