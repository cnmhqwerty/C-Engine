#pragma once
// main header file for the graphics library which exposes the API for the graphics system
#define SDL_MAIN_HANDLED

#include <SDL.h>

namespace Graphics
{
	void GraphicsHello(); // placeholder

	void InitGraphics();
	void StartRender();
	void EndRender();

	SDL_Renderer* GetRenderer(); 
}