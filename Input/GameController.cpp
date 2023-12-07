#include "GameController.h"
#include "SDL_log.h"

#include <algorithm>

#include "SDL_events.h"
#include "SDL_gamecontroller.h"

namespace Input
{
	int GameController::lx = 0;
	int GameController::lastLX = 0;
	int GameController::ly = 0 ;
	int GameController::lastLY = 0;
	int GameController::rx = 0;
	int GameController::lastRX = 0;
	int GameController::ry = 0;
	int GameController::lastRY = 0;

	std::array<bool, GameController ::ButtonCount > GameController::buttons;
	std::array<bool, GameController::ButtonCount> GameController::buttonsDown;
	std::array<bool, GameController::ButtonCount> GameController::buttonsUp;

	void GameController::Init()
	{

	}

	void GameController::Update()
	{

	}


	bool GameController::Button(int button)
	{

	}

	bool GameController::ButtonDown(int button)
	{

	}

	bool GameController::ButtonUp(int button)
	{

	}
};	