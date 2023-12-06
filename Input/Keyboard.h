#pragma once
#include "stdafx.h"
#include <SDL.h>
#include "SDL_keyboard.h"
#include "SDL_keycode.h"
#include <map>
#include <cinttypes>
#include <string>
#include<array>
namespace Input
{
	class Keyboard

	{
	public:
		static void Init();
		static void Update();

		static bool Button(std::string button);
		static bool ButtonDown(std::string button);
		static bool ButtonUp(std::string button);
	private:
		constexpr static const int ButtonCountMax = 101;
		static std::array<bool, ButtonCountMax> buttons;
		static std::array<bool, ButtonCountMax> buttonsDown;
		static std::array<bool, ButtonCountMax> buttonsUp;
		static uint8_t* keyStates;

		static std::map<std::string, SDL_Keycode> keyMap;
		static std::map<SDL_Keycode, uint32_t> keyIndices;
		static int32_t ConvertSDLCode(int32_t code)
		{			
			int32_t codeVal = (uint32_t)code;
			if (codeVal & (1 << 30))
			{
				codeVal &= ~(1 << 30);
				codeVal |= (1 << 16);
			}
			return codeVal;
		}
		Keyboard()
		{

		}

		bool IsKeyDown(SDL_Keycode key)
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

