#pragma once
#include <SDL.h>
#include "SDL_keyboard.h"
#include "SDL_keycode.h"

#include "stdafx.h"
#include "stdafx.h"

/*
#include "FileManager.h"
#include "SaveFormat.h"

/*
#include "SDL.h"
#include "SDL_keyboard.h"

	void InputHello(); // placeholder
}
*/


#include <cinttypes>

namespace Input
{
=======
#include "SDL_joystick.h"

#define SDL_MAIN_HANDLED
//#include "SDL.h"
//#include "SDL_keyboard.h"
/*#include "SDL_joystick.h"

// main header file for the input library which exposes the API for the input system
namespace Input
{
	int SDL_EnableUNICODE(int Enable);
	typedef struct {
		Uint8 scancode;
		SDLKey sym;
		SDLMod mod;
		Uint16 unicode;
	} SDL_keysym;
	
	typedef struct {
		Uint8 type;
		Uint8 state;
		SDL_keysym keysym;
	} SDL_KeyboardEvent;

	void InputHello(); // placeholder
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


		/*void UpdateInput()

		{
			SDL_Event e;
			while (SDL_PollEvent(&e) != 0);
			{
				if (e.type == SDL_KEYDOWN)
					keyStates[e.key.keysym.sym] = 1;
				else if (e.type == SDL_KEYUP)
					keyStates[e.key.keysym.sym] = 0;

			}

		}*/

	};
};

