#pragma once

#include "Game.h"
#include "ReplayController.h"
#include "SimpleAi.h"

#include <SFML/Graphics.hpp>

#include <functional>
#include <optional>
#include <string>
#include <vector>

namespace gomoku
{
	class UiApp
	{
	public:
		int Run();

	private:
		struct Button
		{
			sf::FloatRect rect;
			std::string label;
			std::function<void()> onClick;
		};

		void InitializeButtons();
		void HandleEvents();
		void Update(float deltaSeconds);
		void Render();
		void DrawBoard();
		void DrawPanel();
		void DrawStones();
		void DrawHoverHint();
		void DrawText(const std::string& text, float x, float y, unsigned int size, sf::Color color);
		std::optional<std::pair<int, int>> PickBoardCell(int mouseX, int mouseY) const;
		sf::Vector2f BoardToScreen(int row, int col) const;

		sf::RenderWindow window_;
		sf::Font font_;
		bool fontLoaded_{ false };

		Game game_;
		ReplayController replay_;
		SimpleAi ai_;
		std::vector<Button> buttons_;
		std::vector<std::pair<int, int>> testCase1_;
		std::vector<std::pair<int, int>> testCase2_;
		std::vector<std::pair<int, int>> testCase3_;
	};
}
