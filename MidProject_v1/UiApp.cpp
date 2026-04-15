#include "UiApp.h"
#include "Persistence.h"
#include <SFML/Window.hpp>
#include <cmath>
#include <filesystem>
#include <sstream>

namespace gomoku
{
	namespace
	{
		// margin from the window border to the board, like css:"mx-?? my -??"
		constexpr float BoardOriginX = 40.0f;
		constexpr float BoardOriginY = 40.0f;

		// cell cize, also the distance between two adjacent lines
		// 42x42 is a good size for 15x15 board in 1024x768 window
		constexpr float CellSize = 42.0f;

		// stone radius, so the stone size is 32x32
		constexpr float StoneRadius = 16.0f;

		// mouse click can be within 14.0f pixel from "cell center"
		constexpr float ClickTolerance = 14.0f;

		// set the stone color, black white or transparent for empty
		sf::Color StoneColor(Stone stone)
		{
			if (stone == Stone::Black) return sf::Color(30, 30, 30);
			if (stone == Stone::White) return sf::Color(245, 245, 245);
			return sf::Color::Transparent;
		}
	}

	/**
	 * Run the application, create window, load resources, initialize game state, then enter the main loop to handle events, update game state and render until the window is closed.
	 * bruh ts shit is huge
	 *
	 * \return
	 */
	int UiApp::Run()
	{
		// create a window with 1024x760 size, named "Gomoku 15x15"
		window_.create(sf::VideoMode(sf::Vector2u(1024, 760)), "Gomoku 15x15");
		window_.setFramerateLimit(60);

		// try to load a font
		const std::string fontPath = "NotoSans-Regular.ttf";
		if (std::filesystem::exists(fontPath) && font_.openFromFile(fontPath))
		{
			fontLoaded_ = true;
		}

		// HACK:test case should isolate from unit tests
		testCase1_ = {
			{7, 7}, {0, 0}, {7, 8}, {1, 0}, {7, 9}, {2, 0}, {7, 10}, {3, 0}, {7, 11}
		};
		testCase2_ = {
			{3, 3}, {0, 1}, {4, 4}, {1, 1}, {5, 5}, {2, 1}, {6, 6}, {8, 8}, {7, 7}
		};
		testCase3_ = {
			{10, 2}, {2, 2}, {9, 3}, {3, 2}, {8, 4}, {4, 2}, {7, 5}, {5, 2}, {6, 6}
		};

		// init buttons
		InitializeButtons();

		// main loop, handle events, update game state and render
		sf::Clock frameClock;
		while (window_.isOpen())
		{
			HandleEvents();
			Update(frameClock.restart().asSeconds());
			Render();
		}

		return 0;
	}

	/**
	 * Initialize the buttons on the right panel
	 *
	 */
	void UiApp::InitializeButtons()
	{
		// clear all the existing buttons
		buttons_.clear();

		// buttons are from 700.0f x and 60.0f y
		const float panelX = 700.0f;
		float y = 60.0f;

		// add a button, size is 280x34, with label and onClick callback, then move y for the next button
		auto addButton = [&](const std::string& label, std::function<void()> onClick)
			{
				buttons_.push_back(Button{ sf::FloatRect(sf::Vector2f(panelX, y), sf::Vector2f(280.0f, 34.0f)), label, std::move(onClick) });
				y += 42.0f;
			};

		addButton("New Game", [&]() { replay_.Stop(); game_.Reset(); });
		addButton("Undo (Z)", [&]() { game_.Undo(); });
		addButton("Toggle Undo (U)", [&]() { game_.SetUndoEnabled(!game_.IsUndoEnabled()); });
		addButton("Toggle Timer (T)", [&]() { game_.SetTimerEnabled(!game_.IsTimerEnabled()); });
		addButton("Toggle AI (A)", [&]() { game_.SetAiEnabled(!game_.IsAiEnabled()); });
		addButton("Save (F5)", [&]() { Persistence::SaveToFile("savegame.txt", game_.ExportSnapshot()); });
		addButton("Load (F9)", [&]()
			{
				GameSnapshot snapshot;
				if (Persistence::LoadFromFile("savegame.txt", snapshot))
				{
					replay_.Stop();
					game_.ImportSnapshot(snapshot);
				}
			});
		addButton("Replay (R)", [&]() { replay_.Start(game_.GetHistory()); game_.Reset(); });
		addButton("Run Test1", [&]() { replay_.Stop(); game_.RunScript(testCase1_, "Test1"); });
		addButton("Run Test2", [&]() { replay_.Stop(); game_.RunScript(testCase2_, "Test2"); });
		addButton("Run Test3", [&]() { replay_.Stop(); game_.RunScript(testCase3_, "Test3"); });
	}

	/**
	 * Handle all the pending events, including window close, key press and mouse click. Key press can trigger undo, toggle options, save/load/replay game. Mouse click can place a stone on the board if it's a valid cell and not clicking on a button.
	 *
	 */
	void UiApp::HandleEvents()
	{
		// loop until there is no more pending event
		// if user do more than 1 event in one time, loop it before render.
		// This is why the game is smooth
		while (const std::optional<sf::Event> event = window_.pollEvent())
		{
			// Closed event, close the window
			if (event->is<sf::Event::Closed>())
			{
				window_.close();
				continue;
			}

			// KeyPressed event, check which key is pressed and trigger corresponding action
			// getIf is for checking if the event is key pressed not maus click or some shit
			if (const auto* key = event->getIf<sf::Event::KeyPressed>())
			{
				if (key->code == sf::Keyboard::Key::Z) game_.Undo();
				if (key->code == sf::Keyboard::Key::U) game_.SetUndoEnabled(!game_.IsUndoEnabled());
				if (key->code == sf::Keyboard::Key::T) game_.SetTimerEnabled(!game_.IsTimerEnabled());
				if (key->code == sf::Keyboard::Key::A) game_.SetAiEnabled(!game_.IsAiEnabled());
				if (key->code == sf::Keyboard::Key::R) { replay_.Start(game_.GetHistory()); game_.Reset(); }
				if (key->code == sf::Keyboard::Key::F5) { Persistence::SaveToFile("savegame.txt", game_.ExportSnapshot()); }
				if (key->code == sf::Keyboard::Key::F9)
				{
					// load game snapshot and do replay, if load is successful
					GameSnapshot snapshot;
					if (Persistence::LoadFromFile("savegame.txt", snapshot))
					{
						replay_.Stop();
						game_.ImportSnapshot(snapshot);
					}
				}
			}

			// getIf is mouse click event
			if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>())
			{
				// left click, try to place a stone or click a button
				if (mouse->button == sf::Mouse::Button::Left)
				{
					// Package the mouse position into a Vector2f
					// clickPosition(mouse x pos by float, mouse y pos by float)
					const sf::Vector2f clickPosition(static_cast<float>(mouse->position.x), static_cast<float>(mouse->position.y));
					bool clickedButton = false;

					// loop through all the buttons, check if the click position is within the button's rect
					for (const auto& button : buttons_)
					{
						// if buttons's rect contains the click position, trigger the button's onClick callback and break the loop
						if (button.rect.contains(clickPosition))
						{
							button.onClick();
							clickedButton = true;
							break;
						}
					}

					// if not clicked any button and not replay
					if (!clickedButton && !replay_.IsActive())
					{
						// try to pick a board cell from the mouse position, mouse is floating on board 
						if (const auto cell = PickBoardCell(mouse->position.x, mouse->position.y))
						{
							game_.TryPlace(cell->first, cell->second);
						}
					}
				}
			}
		}
	}

	/**
	 * Update the game state based on the elapsed time.
	 * It's automatic for timer and ai, if timer enabled, it will count down the remaining seconds and end the game if timeout.
	 * If ai enabled and it's ai's turn, it will let ai choose a move and place it on the board.
	 * If replay is active, it will update the replay controller and place the move on the board if there is a new move from replay.
	 *
	 * \param deltaSeconds The time elapsed since the last update, in seconds.
	 */
	void UiApp::Update(float deltaSeconds)
	{
		// Replay
		if (replay_.IsActive())
		{
			// get replay move, if there is a new move from replay, place it on the board
			if (const auto move = replay_.Update(deltaSeconds)) // get move by deltaSeconds from replay
			{
				game_.TryPlace(move->row, move->col); // if we got move from replay, place it.
			}
			return; // done the replay job now, wait for another replay update or other events
		}

		// Timer
		game_.UpdateTimer(deltaSeconds);

		// AI
		if (!game_.IsGameOver() && game_.IsAiEnabled() && game_.GetCurrentPlayer() == Stone::White)
		{
			if (const auto aiMove = ai_.ChooseMove(game_.GetBoard())) // wait for ai to choose move
			{
				game_.TryPlace(aiMove->first, aiMove->second);
			}
		}
	}

	/**
	 * Basic Render Window and any components
	 *
	 */
	void UiApp::Render()
	{
		window_.clear(sf::Color(245, 213, 140));
		DrawBoard();
		DrawStones();
		DrawHoverHint();
		DrawPanel();
		window_.display();
	}

	/**
	 * Draw the board grid, 15x15
	 *
	 */
	void UiApp::DrawBoard()
	{
		for (int index = 0; index < Board::Size; ++index)
		{
			// write a rectangle like a line from cellsize * 14, 1 pixel height
			sf::RectangleShape horizontal(sf::Vector2f(CellSize * (Board::Size - 1), 1.0f));

			// horizon: set the position with marginXY, Y need + index * cellsize, for 15 lines
			horizontal.setPosition(sf::Vector2f(BoardOriginX, BoardOriginY + index * CellSize));
			horizontal.setFillColor(sf::Color(70, 50, 30));
			window_.draw(horizontal);

			// vertical
			sf::RectangleShape vertical(sf::Vector2f(1.0f, CellSize * (Board::Size - 1)));
			vertical.setPosition(sf::Vector2f(BoardOriginX + index * CellSize, BoardOriginY));
			vertical.setFillColor(sf::Color(70, 50, 30));
			window_.draw(vertical);
		}
	}

	/**
	 * Draw the right panel with buttons and status
	 *
	 */
	void UiApp::DrawPanel()
	{
		// Panel position and size, with white background and some transparency, and a border
		sf::RectangleShape panel(sf::Vector2f(300.0f, 700.0f));
		panel.setPosition(sf::Vector2f(690.0f, 20.0f));
		panel.setFillColor(sf::Color(255, 255, 255, 210));
		panel.setOutlineColor(sf::Color(120, 120, 120));
		panel.setOutlineThickness(1.0f);
		window_.draw(panel);

		// Draw the game status
		DrawText("Gomoku 15x15", 710.0f, 26.0f, 24, sf::Color::Black);
		DrawText(std::string("Turn: ") + StoneName(game_.GetCurrentPlayer()), 710.0f, 490.0f, 18, sf::Color::Black);
		DrawText(std::string("Undo: ") + (game_.IsUndoEnabled() ? "ON" : "OFF"), 710.0f, 520.0f, 18, sf::Color::Black);
		DrawText(std::string("Timer: ") + (game_.IsTimerEnabled() ? "ON" : "OFF"), 710.0f, 548.0f, 18, sf::Color::Black);
		DrawText(std::string("AI: ") + (game_.IsAiEnabled() ? "ON" : "OFF"), 710.0f, 576.0f, 18, sf::Color::Black);

		// If timer enabled and game not over, show the remaining seconds with 1 decimal place
		if (game_.IsTimerEnabled() && !game_.IsGameOver())
		{
			// storage the output into oss and let DrawText draw the oss string.
			std::ostringstream oss;
			oss << "Remain: " << static_cast<int>(std::ceil(game_.GetRemainingSeconds())) << "s";
			DrawText(oss.str(), 710.0f, 604.0f, 18, sf::Color(180, 0, 0));
		}

		// Draw Status
		DrawText("Status:", 710.0f, 632.0f, 18, sf::Color::Black);
		DrawText(game_.GetStatus(), 710.0f, 656.0f, 16, sf::Color(20, 20, 20));

		// Draw buttons
		for (const auto& button : buttons_)
		{
			sf::RectangleShape rectangle(button.rect.size);
			rectangle.setPosition(button.rect.position);
			rectangle.setFillColor(sf::Color(230, 230, 235));
			rectangle.setOutlineThickness(1.0f);
			rectangle.setOutlineColor(sf::Color(120, 120, 120));
			window_.draw(rectangle);
			DrawText(button.label, button.rect.position.x + 10.0f, button.rect.position.y + 7.0f, 14, sf::Color::Black);
		}

		// If game over, show the winner with a semi-transparent overlay
		if (game_.IsGameOver())
		{
			sf::RectangleShape overlay(sf::Vector2f(620.0f, 80.0f));
			overlay.setPosition(sf::Vector2f(20.0f, 650.0f));
			overlay.setFillColor(sf::Color(0, 0, 0, 170));
			window_.draw(overlay);
			DrawText(std::string("Game Over - Winner: ") + StoneName(game_.GetWinner()), 34.0f, 668.0f, 24, sf::Color::Yellow);
		}
	}

	/**
	 * Draw stone by game.GetBoard()
	 *
	 */
	void UiApp::DrawStones()
	{
		for (int row = 0; row < Board::Size; ++row)
		{
			for (int col = 0; col < Board::Size; ++col)
			{
				const Stone stone = game_.GetBoard().At(row, col);
				if (stone == Stone::Empty) // if the cell is empty, skip drawing, move to next cell
				{
					continue;
				}

				// stone shape and color
				sf::CircleShape shape(StoneRadius);
				shape.setOrigin(sf::Vector2f(StoneRadius, StoneRadius));
				shape.setPosition(BoardToScreen(row, col));
				shape.setFillColor(StoneColor(stone));
				shape.setOutlineThickness(1.0f);
				shape.setOutlineColor(stone == Stone::White ? sf::Color(80, 80, 80) : sf::Color(10, 10, 10));
				window_.draw(shape);
			}
		}
	}

	/**
	 * Draw hover hint for the current player's stone on cell center
	 *
	 */
	void UiApp::DrawHoverHint()
	{
		if (game_.IsGameOver() || replay_.IsActive())
		{
			return;
		}

		const sf::Vector2i mouse = sf::Mouse::getPosition(window_);
		if (const auto cell = PickBoardCell(mouse.x, mouse.y))
		{
			if (game_.GetBoard().At(cell->first, cell->second) == Stone::Empty)
			{
				sf::CircleShape hint(StoneRadius - 4.0f);
				hint.setOrigin(sf::Vector2f(StoneRadius - 4.0f, StoneRadius - 4.0f)); // hint origin is smaller than stone
				hint.setPosition(BoardToScreen(cell->first, cell->second));
				sf::Color color = StoneColor(game_.GetCurrentPlayer());
				color.a = 120;
				hint.setFillColor(color);
				window_.draw(hint);
			}
		}
	}

	/**
	 * Draw text on the window, for every text we want to draw
	 *
	 * \param text The text to draw
	 * \param x The x-coordinate of the text
	 * \param y The y-coordinate of the text
	 * \param size The font size of the text
	 * \param color The color of the text
	 */
	void UiApp::DrawText(const std::string& text, float x, float y, unsigned int size, sf::Color color)
	{
		// only draw text when font is loaded
		if (!fontLoaded_)
		{
			return;
		}

		sf::Text drawable(font_, text, size);
		drawable.setFillColor(color);
		drawable.setPosition(sf::Vector2f(x, y));
		window_.draw(drawable);
	}

	/**
	 * Pick the board cell based on the mouse position
	 *
	 * \param mouseX The x-coordinate of the mouse
	 * \param mouseY The y-coordinate of the mouse
	 * \return An optional pair of row and column indices if a valid cell is picked, std::nullopt otherwise
	 */
	std::optional<std::pair<int, int>> UiApp::PickBoardCell(int mouseX, int mouseY) const
	{
		// mouse position - origin = 0~cellsize*14
		// so that we can get where the mouse is nearby which cell
		const float fx = (mouseX - BoardOriginX) / CellSize;
		const float fy = (mouseY - BoardOriginY) / CellSize;
		const int col = static_cast<int>(std::round(fx));
		const int row = static_cast<int>(std::round(fy));

		// out of board
		if (row < 0 || row >= Board::Size || col < 0 || col >= Board::Size)
		{
			return std::nullopt;
		}

		const sf::Vector2f point = BoardToScreen(row, col); // get real cell center point pos
		const float dx = static_cast<float>(mouseX) - point.x;
		const float dy = static_cast<float>(mouseY) - point.y;
		const float distance = std::sqrt(dx * dx + dy * dy); // mouse distance to cell center
		if (distance > ClickTolerance) // if mouse is too far from cell center, consider it not
		{
			return std::nullopt;
		}

		return std::make_pair(row, col);
	}

	/**
	 * Convert board cell coordinates to screen coordinates for drawing
	 *
	 * \param row The row index of the cell
	 * \param col The column index of the cell
	 * \return The screen coordinates corresponding to the center of the specified cell
	 */
	sf::Vector2f UiApp::BoardToScreen(int row, int col) const
	{
		return sf::Vector2f(BoardOriginX + col * CellSize, BoardOriginY + row * CellSize);
	}
}
