#pragma once
#include <SDL.h>
#include "SDL_keyboard.h"
#include "SDL_keycode.h"

/*
#include "SDL.h"
#include "SDL_keyboard.h"
#include "SDL_joystick.h"
#include <map>

#define SDL_MAIN_HANDLED
namespace Input
{
	void InputHello(); // placeholder


	class KeyboardInput
	{
		bool* keyStates; 
		const int numKeys = SDL_KeyCode::SDLK_ENDCALL;
		std::map<std::string, SDL_KeyCode> keyMap;
	public:
		KeyboardInput()
		{
			keyStates = new bool[numKeys];
			for (int i = 0; i < numKeys; i++)
				keyStates[i] = 0;

			// a simple key map, optional to use, maybe easier for scripts
			keyMap["left"] = SDLK_LEFT;
			keyMap["right"] = SDLK_RIGHT;
			keyMap["up"] = SDLK_UP;
			keyMap["down"] = SDLK_DOWN;

		}
		~KeyboardInput()
		{
			delete[] keyStates;
		}
		void Update()
		{
			SDL_Event event;
			while (SDL_PollEvent(&event)) {
				/* We are only worried about SDL_KEYDOWN and SDL_KEYUP events */
				switch (event.type) {
				case SDL_KEYDOWN:
					keyStates[event.key.keysym.sym] = 1;
					break;

				case SDL_KEYUP:
					keyStates[event.key.keysym.sym] = 0;
					break;

				default:
					break;
				}
			}
		}
		bool IsKeyDown(SDL_KeyCode key)
		{
			return keyStates[key];
		}
		bool IsKeyDown(const std::string& name)
		{
			if (keyMap.find(name) == keyMap.end())
				return 0;
			return keyStates[keyMap[name]];
		}

	};
}
*/

#include <cinttypes>

namespace Input
{
	class Input
	{
		uint8_t* keyStates;
		Input()
		{
			int numKeyTypes = SDL_KeyCode::SDLK_ENDCALL;
			keyStates = new uint8_t[numKeyTypes];
			for (int i = 0; i < numKeyTypes; i++)
				keyStates[i] = 0;
		}

		void UpdateInput()
		{
			// in here, poll events, set the keys 1 or 0 
		}

		bool IsKeyDown(SDL_KeyCode key)
		{
			return keyStates[key];
		}

		void UpdateInput() 
		{
			SDL_Event e;
			while (SDL_PollEvent(&e) != 0);
			{
				if (e.type == SDL_KEYDOWN)
					keyStates[e.key.keysym.sym] = 1;
				else if (e.type == SDL_KEYUP)
					keyStates[e.key.keysym.sym] = 0;

			}
		}
		
	};
}
