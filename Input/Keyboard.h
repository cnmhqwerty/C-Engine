#pragma once
#include <SDL.h>
#include "SDL_keyboard.h"
#include "SDL_keycode.h"
#include <map>
#include <cinttypes>
#include "stdafx.h"

namespace Input
{
	class Keyboard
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
		Keyboard()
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
			keyMap["a"] = ConvertSDLCode(SDLK_a);
			keyMap["b"] = ConvertSDLCode(SDLK_b);
			keyMap["c"] = ConvertSDLCode(SDLK_c);
			keyMap["d"] = ConvertSDLCode(SDLK_d);
			keyMap["e"] = ConvertSDLCode(SDLK_e);
			keyMap["f"] = ConvertSDLCode(SDLK_f);
			keyMap["g"] = ConvertSDLCode(SDLK_g);
			keyMap["h"] = ConvertSDLCode(SDLK_h);
			keyMap["i"] = ConvertSDLCode(SDLK_i);
			keyMap["j"] = ConvertSDLCode(SDLK_j);
			keyMap["k"] = ConvertSDLCode(SDLK_k);
			keyMap["l"] = ConvertSDLCode(SDLK_l);
			keyMap["m"] = ConvertSDLCode(SDLK_m);
			keyMap["n"] = ConvertSDLCode(SDLK_n);
			keyMap["o"] = ConvertSDLCode(SDLK_o);
			keyMap["p"] = ConvertSDLCode(SDLK_p);
			keyMap["q"] = ConvertSDLCode(SDLK_q);
			keyMap["r"] = ConvertSDLCode(SDLK_r);
			keyMap["s"] = ConvertSDLCode(SDLK_s);
			keyMap["t"] = ConvertSDLCode(SDLK_t);
			keyMap["u"] = ConvertSDLCode(SDLK_u);
			keyMap["v"] = ConvertSDLCode(SDLK_v);
			keyMap["w"] = ConvertSDLCode(SDLK_w);
			keyMap["x"] = ConvertSDLCode(SDLK_x);
			keyMap["y"] = ConvertSDLCode(SDLK_y);
			keyMap["z"] = ConvertSDLCode(SDLK_z);
			keyMap[0] = ConvertSDLCode(SDLK_0);
			keyMap[1] = ConvertSDLCode(SDLK_1);
			keyMap[2] = ConvertSDLCode(SDLK_2);
			keyMap[3] = ConvertSDLCode(SDLK_3);
			keyMap[4] = ConvertSDLCode(SDLK_4);
			keyMap[5] = ConvertSDLCode(SDLK_5);
			keyMap[6] = ConvertSDLCode(SDLK_6);
			keyMap[7] = ConvertSDLCode(SDLK_7);
			keyMap[8] = ConvertSDLCode(SDLK_8);
			keyMap[0] = ConvertSDLCode(SDLK_9);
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

	/*
	class Keyboard
	{
	public:
		static void Init();
		static void Update();

		static bool Button(int button);
		static bool ButtonDown(int button);
		static bool ButtonUp(int button);

	private:
		constexpr static const int ButtonCount = 101;		
		static std::array<bool, ButtonCount> buttons;
		static std::array<bool, ButtonCount> buttonsDown;
		static std::array<bool, ButtonCount> buttonsUp;
	};*/



//enum
//{
//	INPUT_KEYBOARD_W = 1,
//	INPUT_KEYBOARD_A = 2,
//	INPUT_KEYBOARD_S = 3,
//	INPUT_KEYBOARD_D = 4,
//};