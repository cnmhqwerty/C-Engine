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


	}
	class Input
	{
		uint8_t* keyStates;
		std::map<std::string, int32_t> keyMap;

		int32_t ConvertSDLCode(int32_t code)
		{
			// Some SDL keycodes have the (1<<30) bit set, change this to (1<<16) instead, so we aren't allocating
			// a gigabyte of memory just for the keyboard input!
			int32_t codeVal = (uint32_t)code;
			if (codeVal & (1 << 30))
			{
				codeVal &= ~(1 << 30);
				codeVal |= (1 << 16);
			}
			return codeVal;
		}
	public:
		Input()
		{
			int numKeyTypes = ConvertSDLCode(SDL_KeyCode::SDLK_ENDCALL);
			keyStates = new uint8_t[numKeyTypes];
			for (int i = 0; i < numKeyTypes; i++)
				keyStates[i] = 0;

			// a simple key map, optional to use, maybe easier for scripts
			keyMap["left"] = ConvertSDLCode(SDLK_LEFT);
			keyMap["right"] = ConvertSDLCode(SDLK_RIGHT);
			keyMap["up"] = ConvertSDLCode(SDLK_UP);
			keyMap["down"] = ConvertSDLCode(SDLK_DOWN);

		}

		bool IsKeyDown(SDL_KeyCode key)
		{
			return keyStates[ConvertSDLCode(key)];
		}

		bool IsKeyDown(const std::string& name)
		{
			if (keyMap.find(name) == keyMap.end())
				return 0;
			return keyStates[keyMap[name]];
		}

		void UpdateInput()
		{
			SDL_Event e;
			while (SDL_PollEvent(&e) != 0)
			{
				if (e.type == SDL_KEYDOWN)
					keyStates[ConvertSDLCode(e.key.keysym.sym)] = 1;
				else if (e.type == SDL_KEYUP)
					keyStates[ConvertSDLCode(e.key.keysym.sym)] = 0;

			}
		}
	};

	


}