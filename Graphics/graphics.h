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
			window = SDL_CreateWindow("Hello SDL", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, Width, Height, 0);
			renderer = SDL_CreateRenderer(window, NULL, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
			sheetmanager = new SheetManager(renderer);
		}
	public:
		Graphics(int w, int h)
		{
			InitWindow(w, h);
			windowW = w;
			windowH = h;
		}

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

		void StartRender()
		{
			SDL_RenderClear(renderer);
		}

		void DrawSprite(const char* Filename, int X, int Y, int W, int H, double angle = 0.0) {// give the filepath and the start x,y position and the size on the screen
			SDL_Texture* txt{};
			if (sheetmanager->getSheet(Filename, true)) {
				txt = sheetmanager->getSheet(Filename, true);
			}
			else {//failsafe if sprite image isnt added
				sheetmanager->addspritesheet(Filename);
				DrawSprite(Filename, X, Y, W, H, angle);
			}
			SDL_Rect rect{};
			rect.x = X;
			rect.y = Y;
			rect.w = W;
			rect.h = H;

			SDL_Point center = { W / 2, H / 2 }; // rotation center is the center of the sprite

			SDL_RenderCopyEx(renderer, txt, NULL, &rect, angle, &center, SDL_FLIP_NONE);
			//SDL_RenderCopy(renderer, txt, NULL, &rect);
		}

		void DrawSpriteFromSheet(const char* Sheetname, SDL_Rect* PosAndSize, SDL_Rect* SpritePosAndSize) {
			SDL_Texture* txt{};
			if (sheetmanager->getSheet(Sheetname, true)) {
				txt = sheetmanager->getSheet(Sheetname, true);
			}
			else {
				sheetmanager->addspritesheet(Sheetname);
				DrawSpriteFromSheet(Sheetname, PosAndSize, SpritePosAndSize);
			}

			SDL_RenderCopy(renderer, txt, PosAndSize, SpritePosAndSize);

		}

		void FinishRender()
		{
			SDL_RenderPresent(renderer);
		}
	};
}