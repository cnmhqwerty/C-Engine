
#include "Mouse.h"
#include "SDL_log.h"

#include <algorithm>
#include "SDL_mouse.h"

namespace Input
{
	int Mouse::x = 0;
	int Mouse::lastX = 0;
	int Mouse::y = 0;
	int Mouse::lastY = 0;

	std::array<bool, Mouse::ButtonCount> Mouse::buttons;
	std::array<bool, Mouse::ButtonCount> Mouse::buttonsDown;
	std::array<bool, Mouse::ButtonCount> Mouse::buttonsUp;

	void Mouse::Init() 
	{
		std::fill(buttons.begin(), buttons.end(), false);
		std::fill(buttonsDown.begin(), buttonsDown.end(), false);
		std::fill(buttonsUp.begin(), buttonsUp.end(), false);

	}

	void Mouse::Update() 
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

	bool Mouse::Button(int button) 
	{
		_ASSERT(button >= INPUT_MOUSE_FIRST && button <= INPUT_MOUSE_LAST, "INVALID MOUSE INPUT");

		if (button >= INPUT_MOUSE_FIRST && button <= INPUT_MOUSE_LAST) 
		{
			return buttons[button -1];

		}
		return false;

	}

	bool Mouse::ButtonDown(int button)
	{

		_ASSERT(button >= INPUT_MOUSE_FIRST && button <= INPUT_MOUSE_LAST, "INVALID MOUSE INPUT");

		if (button >= INPUT_MOUSE_FIRST && button <= INPUT_MOUSE_LAST)
		{
			return buttonsDown[button - 1];

		}
		return false;


	}

	bool Mouse::ButtonUp(int button)
	{
		_ASSERT(button >= INPUT_MOUSE_FIRST && button <= INPUT_MOUSE_LAST, "INVALID MOUSE INPUT");

		if (button >= INPUT_MOUSE_FIRST && button <= INPUT_MOUSE_LAST)
		{
			return buttonsUp[button - 1];

		}
		return false;
	}

	
}

