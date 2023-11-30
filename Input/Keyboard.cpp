#include "Keyboard.h"
#include "SDL_log.h"
#include <algorithm>
#include "SDL_mouse.h"
#include <map>
namespace Input
{
	std::array<bool, Keyboard::ButtonCountMax> Keyboard::buttons;
	std::array<bool, Keyboard::ButtonCountMax> Keyboard::buttonsDown;
	std::array<bool, Keyboard::ButtonCountMax> Keyboard::buttonsUp;

	std::map<std::string, SDL_Keycode> Keyboard::keyMap;
	std::map<SDL_Keycode, uint32_t> Keyboard::keyIndices;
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

		SDL_Event e;

		while (SDL_PollEvent(&e) != 0)
		{
			if (e.type == SDL_KEYDOWN)
			{
				SDL_Keycode code = e.key.keysym.sym;
				buttonsDown[keyIndices[code]] = true;
				buttons[keyIndices[code]] = true;
			}
			else if (e.type == SDL_KEYUP )
			{
				SDL_Keycode code = e.key.keysym.sym;
				buttonsUp[keyIndices[code]] = true;
				buttons[keyIndices[code]] = false;

			}
		}
	}

	bool Keyboard::Button(std::string button)
	{
		if (keyMap.find(button) == keyMap.end())
			return false; // unmapped key0
		uint32_t index = keyIndices[keyMap[button]];

		
			return buttons[index];

		
		return false;

	}

	bool Keyboard::ButtonDown(std::string buttondown)
	{
		if (keyMap.find(buttondown) == keyMap.end())
			return false; // unmapped key0
		uint32_t index = keyIndices[keyMap[buttondown]];
		

		return false;


	}

	bool Keyboard::ButtonUp(std::string buttonup)
	{
		if (keyMap.find(buttonup) == keyMap.end())
			return false; // unmapped key0
		uint32_t index = keyIndices[keyMap[buttonup]];

		
		return false;
	}
}