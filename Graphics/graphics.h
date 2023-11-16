#pragma once
#define SDL_MAIN_HANDLED

#include <SDL.h>
#include "SheetManager.h"
// main header file for the graphics library which exposes the API for the graphics system
namespace Graphics
{
	void GraphicsHello(); // placeholder


	class Graphics
	{
		int windowW, windowH;
		SDL_Window* window = NULL;
		SDL_Renderer* renderer = NULL;
		SheetManager* sheetmanager;

		void InitWindow(int Width, int Height)
		{
			SDL_Init(SDL_INIT_EVERYTHING);
			window = SDL_CreateWindow("Hello SDL", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, Width, Height, SDL_WINDOW_RESIZABLE);
			renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
			sheetmanager = new SheetManager(renderer);
		}
	public:
		Graphics(int w, int h)
		{
			InitWindow(w, h);
			windowW = w;
			windowH = h;
		}
		SDL_Renderer* GetRenderer() { return renderer; }
		void AddSheet(const char* FileName, bool IsSpriteSheet) {//give the filepath and define if its a spritesheet
			if (IsSpriteSheet) {
				sheetmanager->addspritesheet(FileName);
			}
			else {
				sheetmanager->addtexturesheet(FileName);
			}
		}

		void QuitWIndow()
		{
			SDL_DestroyRenderer(renderer);
			SDL_DestroyWindow(window);
			SDL_Quit();
		}

		SDL_Window* GetWindow() { return window;  }
		void StartRender()
		{
			SDL_RenderClear(renderer);
		}

		void DrawSprite(const char* Filename, int X, int Y, int W, int H) {// give the filepath and the start x,y position and the size on the screen
			SDL_Texture* txt{};
			if (sheetmanager->getSheet(Filename, true)) {
				txt = sheetmanager->getSheet(Filename, true);
			}
			else {//failsafe if sprite image isnt added
				sheetmanager->addspritesheet(Filename);
				DrawSprite(Filename, X, Y, W, H);
			}
			SDL_Rect rect{};
			rect.x = X;
			rect.y = Y;
			rect.w = W;
			rect.h = H;
			SDL_RenderCopy(renderer, txt, NULL, &rect);
		}

		void FinishRender()
		{
			SDL_RenderPresent(renderer);
		}
	};
}