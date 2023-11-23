#pragma once
#include <SDL.h>
#include "SDL_keyboard.h"
#include "SDL_keycode.h"
#include <map>
#include <cinttypes>
#include "stdafx.h"
#include "FileManager.h"
#include "SaveFormat.h"



namespace Input
{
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
			keyMap[""] = ConvertSDLCode();
			keyMap[""] = ConvertSDLCode();
			keyMap[""] = ConvertSDLCode();
			keyMap[""] = ConvertSDLCode();
			keyMap[""] = ConvertSDLCode();
			keyMap[""] = ConvertSDLCode();
			keyMap[""] = ConvertSDLCode();
			keyMap[""] = ConvertSDLCode();
			keyMap[""] = ConvertSDLCode();
			keyMap[""] = ConvertSDLCode();
			keyMap[""] = ConvertSDLCode();
			keyMap[""] = ConvertSDLCode();
			keyMap[""] = ConvertSDLCode();
			keyMap[""] = ConvertSDLCode();
			keyMap[""] = ConvertSDLCode();
			keyMap[""] = ConvertSDLCode();
			keyMap[""] = ConvertSDLCode();
			keyMap[""] = ConvertSDLCode();
			keyMap[""] = ConvertSDLCode();
			keyMap[""] = ConvertSDLCode();
			keyMap[""] = ConvertSDLCode();
			keyMap[""] = ConvertSDLCode();
			keyMap[""] = ConvertSDLCode();
			SDLK_a
				SDLK_b
				SDLK_c
				SDLK_d
				SDLK_e
				SDLK_f
				SDLK_g
				SDLK_h
				SDLK_i
				SDLK_j
				SDLK_k
				SDLK_l
				SDLK_m
				SDLK_n
				SDLK_o
				SDLK_p
				SDLK_q
				SDLK_r
				SDLK_s
				SDLK_t
				SDLK_u
				SDLK_v
				SDLK_w
				SDLK_x
				SDLK_y
				SDLK_z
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