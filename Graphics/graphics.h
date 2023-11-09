#pragma once
#define SDL_MAIN_HANDLED

#include <SDL.h>
// main header file for the graphics library which exposes the API for the graphics system
namespace Graphics
{
	void GraphicsHello(); // placeholder


	class Graphics
	{
		int windowW, windowH;
		SDL_Window* window = NULL;
		SDL_Renderer* renderer = NULL;

		void InitWindow(int Width, int Height)
		{
			SDL_Init(SDL_INIT_EVERYTHING);
			window = SDL_CreateWindow("Hello SDL", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, Width, Height, 0);
			renderer = SDL_CreateRenderer(window, NULL, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
		}
	public:
		Graphics(int w, int h)
		{
			InitWindow(w, h);
			windowW = w;
			windowH = h;
		}

		void QuitWIndow()
		{
			SDL_DestroyRenderer(renderer);
			SDL_DestroyWindow(window);
			SDL_Quit();
		}

		void StartRender()
		{
			SDL_RenderClear(renderer);
		}

		void FinishRender()
		{
			SDL_RenderPresent(renderer);
		}
	};
}