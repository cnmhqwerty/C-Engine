#include "Keyboard.h"
#include "SDL_log.h"
#include <algorithm>
#include "SDL_mouse.h"

namespace Input
{
	

	std::array<bool, Keyboard::ButtonCount> Keyboard::buttons;
	std::array<bool, Keyboard::ButtonCount> Keyboard::buttonsDown;
	std::array<bool, Keyboard::ButtonCount> Keyboard::buttonsUp;

	void Keyboard::Init()
	{
		std::fill(buttons.begin(), buttons.end(), false);
		std::fill(buttonsDown.begin(), buttonsDown.end(), false);
		std::fill(buttonsUp.begin(), buttonsUp.end(), false);

	}

	void Keyboard::Update()
	{

		std::fill(buttonsDown.begin(), buttonsDown.end(), false);
		std::fill(buttonsUp.begin(), buttonsUp.end(), false);

		Uint32 state = SDL_GetMouseState(&x, &y);

		for (int i = 0; i < ButtonCount; i++)
		{
			bool wasPressed = buttons[i];
			buttons[i] = state & SDL_BUTTON(i + 1);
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

	bool Keyboard::Button(int button)
	{
		_ASSERT(button >= INPUT_MOUSE_FIRST && button <= INPUT_MOUSE_LAST, "INVALID MOUSE INPUT");

		if (button >= INPUT_MOUSE_FIRST && button <= INPUT_MOUSE_LAST)
		{
			return buttons[button - 1];

		}
		return false;

	}

	bool Keyboard::ButtonDown(int button)
	{

		_ASSERT(button >= INPUT_MOUSE_FIRST && button <= INPUT_MOUSE_LAST, "INVALID MOUSE INPUT");

		if (button >= INPUT_MOUSE_FIRST && button <= INPUT_MOUSE_LAST)
		{
			return buttonsDown[button - 1];

		}
		return false;


	}

	bool Keyboard::ButtonUp(int button)
	{
		_ASSERT(button >= INPUT_MOUSE_FIRST && button <= INPUT_MOUSE_LAST, "INVALID MOUSE INPUT");

		if (button >= INPUT_MOUSE_FIRST && button <= INPUT_MOUSE_LAST)
		{
			return buttonsUp[button - 1];

		}
		return false;
	}


}