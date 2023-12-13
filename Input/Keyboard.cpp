#include "Keyboard.h"
#include "Joystick.h"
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
	uint8_t* Keyboard::keyStates = nullptr;

	void Keyboard::Init()
	{
		std::fill(buttons.begin(), buttons.end(), false);
		std::fill(buttonsDown.begin(), buttonsDown.end(), false);
		std::fill(buttonsUp.begin(), buttonsUp.end(), false);

		// a simple key map, optional to use, maybe easier for scripts
		keyMap["left"] = SDLK_LEFT;
		keyMap["right"] = SDLK_RIGHT;
		keyMap["up"] = SDLK_UP;
		keyMap["down"] = SDLK_DOWN;
		keyMap["space"] = SDLK_SPACE;
		keyMap["return"] = SDLK_RETURN;
		keyMap["escape"] = SDLK_ESCAPE;
		keyMap["a"] = SDLK_a;
		keyMap["b"] = SDLK_b;
		keyMap["c"] = SDLK_c;
		keyMap["d"] = SDLK_d;
		keyMap["e"] = SDLK_e;
		keyMap["f"] = SDLK_f;
		keyMap["g"] = SDLK_g;
		keyMap["h"] = SDLK_h;
		keyMap["i"] = SDLK_i;
		keyMap["j"] = SDLK_j;
		keyMap["k"] = SDLK_k;
		keyMap["l"] = SDLK_l;
		keyMap["m"] = SDLK_m;
		keyMap["n"] = SDLK_n;
		keyMap["o"] = SDLK_o;
		keyMap["p"] = SDLK_p;
		keyMap["q"] = SDLK_q;
		keyMap["r"] = SDLK_r;
		keyMap["s"] = SDLK_s;
		keyMap["t"] = SDLK_t;
		keyMap["u"] = SDLK_u;
		keyMap["v"] = SDLK_v;
		keyMap["w"] = SDLK_w;
		keyMap["x"] = SDLK_x;
		keyMap["y"] = SDLK_y;
		keyMap["z"] = SDLK_z;
		keyMap["0"] = SDLK_0;
		keyMap["1"] = SDLK_1;
		keyMap["2"] = SDLK_2;
		keyMap["3"] = SDLK_3;
		keyMap["4"] = SDLK_4;
		keyMap["5"] = SDLK_5;
		keyMap["6"] = SDLK_6;
		keyMap["7"] = SDLK_7;
		keyMap["8"] = SDLK_8;
		keyMap["9"] = SDLK_9;
		uint32_t index = 0;
		for (auto v : keyMap)
		{
			keyIndices[v.second] = index++;
		}

	}

	void Keyboard::Update()
	{
		std::fill(buttonsDown.begin(), buttonsDown.end(), false);
		std::fill(buttonsUp.begin(), buttonsUp.end(), false);

		SDL_Event e;

		while (SDL_PollEvent(&e) != 0)
		{
			if (e.type == SDL_CONTROLLERDEVICEADDED)
				Joystick::OnJoystickConnected(e.cdevice);
			if (e.type == SDL_CONTROLLERDEVICEREMOVED)
				Joystick::OnJoystickDisconnected(e.cdevice);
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
	}

	bool Keyboard::ButtonDown(std::string buttonDown)
	{
		if (keyMap.find(buttonDown) == keyMap.end())
			return false; // unmapped key0
		uint32_t index = keyIndices[keyMap[buttonDown]];
		return buttonsDown[index];
	}

	bool Keyboard::ButtonUp(std::string buttonUp)
	{
		if (keyMap.find(buttonUp) == keyMap.end())
			return false; // unmapped key0
		uint32_t index = keyIndices[keyMap[buttonUp]];
		return buttonsUp[index];
	}
}