#pragma once
/*
#include "SDL.h"
#include "SDL_keyboard.h"
#include "SDL_joystick.h"
=======
#define SDL_MAIN_HANDLED
//#include "SDL.h"
//#include "SDL_keyboard.h"
/*#include "SDL_joystick.h"
>>>>>>> Stashed changes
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
<<<<<<< Updated upstream

=======
	// fix this before committing to main branch. Include path fixed, but SDLKey is not found
>>>>>>> Stashed changes
	void InputHello(); // placeholder
}
*/