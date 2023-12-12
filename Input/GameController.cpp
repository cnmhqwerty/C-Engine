#if 0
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

	SDL_GameController* gamecontroller;
	SDL_GameControllerAxis axis;

	std::array<bool, GameController ::ButtonCount > GameController::buttons;
	std::array<bool, GameController::ButtonCount> GameController::buttonsDown;
	std::array<bool, GameController::ButtonCount> GameController::buttonsUp;

	void GameController::Init()
	{
		std::fill(buttons.begin(), buttons.end(), false);
		std::fill(buttonsDown.begin(), buttons.end(), false);
		std::fill(buttonsUp.begin(), buttons.end(), false);
	}

	void GameController::Update()
	{
		std::fill(buttonsDown.begin(), buttonsDown.end(), false);
		std::fill(buttonsUp.begin(), buttonsUp.end(), false);

		Sint16 leftStickState = SDL_GameControllerGetAxis(gamecontroller,axis);
		Sint16 rightStickState = SDL_GameControllerGetAxis(gamecontroller,axis);

		for (int i = 0; i < ButtonCount; i++)
		{
			bool wasPressed = buttons[i];
			buttons[i] = leftStickState & SDL_BUTTON(i + 1);
			bool isPressed = buttons[i];

			if (wasPressed && !isPressed)
			{
				buttonsUp[i] = true;
			}
			else if (!wasPressed && isPressed)
			{
				buttonsDown[i] = true;
			}
		}
		for (int i = 0; i < ButtonCount; i++)
		{
			bool wasPressed = buttons[i];
			buttons[i] = rightStickState & SDL_BUTTON(i + 1);
			bool isPressed = buttons[i];

			if (wasPressed && !isPressed)
			{
				buttonsUp[i] = true;
			}
			else if (!wasPressed && isPressed)
			{
				buttonsDown[i] = true;
			}
		}

	}

	bool GameController::Button(int button)
	{

		_ASSERT(button >= SDL_CONTROLLER_BUTTON_FIRST && button <= SDL_CONTROLLER_BUTTON_LAST, "INVALID MOUSE INPUT");

		if (button >= SDL_CONTROLLER_BUTTON_FIRST && button <= SDL_CONTROLLER_BUTTON_LAST)
		{
			return buttons[button - 1];

		}
		return false;

	}

	bool GameController::ButtonDown(int button)
	{
		_ASSERT(button >= SDL_CONTROLLER_BUTTON_FIRST && button <= SDL_CONTROLLER_BUTTON_LAST, "INVALID MOUSE INPUT");

		if (button >= SDL_CONTROLLER_BUTTON_FIRST && button <= SDL_CONTROLLER_BUTTON_LAST)
		{
			return buttonsDown[button - 1];

		}
		return false;



	}

	bool GameController::ButtonUp(int button)
	{

		_ASSERT(button >= SDL_CONTROLLER_BUTTON_FIRST && button <= SDL_CONTROLLER_BUTTON_LAST, "INVALID MOUSE INPUT");

		if (button >= SDL_CONTROLLER_BUTTON_FIRST && button <= SDL_CONTROLLER_BUTTON_LAST)
		{
			return buttonsUp[button - 1];

		}
		return false;

	}
};	
#endif
