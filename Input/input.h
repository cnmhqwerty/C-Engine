#pragma once
namespace Input
{
	void InputHello(); // placeholder
	void InputMain();
}

// : https://github.com/SonarSystems/SDL-2-Tutorials/blob/master/Tutorial%20007_Mouse%20Events/main.cpp This has both code for the mouse and keyboard stuff. 
/*#include <SDL.h>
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
@@ -32,4 +36,45 @@ namespace Input
>>>>>>> Stashed changes
	void InputHello(); // placeholder
}
*/


/*#include <cinttypes>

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
};*/