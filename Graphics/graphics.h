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
		friend class SpriteRenderComponent;
		int windowW, windowH;
		SDL_Window* window = NULL;
		SDL_Renderer* renderer = NULL;
		SheetManager* sheetmanager;

		const char* currentImage;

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
			currentImage = "../Graphics/Images/image1.png"; //for now the first image we had before
		}

		void AddSheet(/*const char* FileName,*/ bool IsSpriteSheet) {//give the filepath and define if its a spritesheet
			if (currentImage) {
				sheetmanager->addspritesheet(currentImage);
			}
			else {
				sheetmanager->addtexturesheet(currentImage);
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
		void save_texture(const char* file_name, SDL_Renderer* renderer, SDL_Texture* texture);
		SDL_Texture* clipTexture(SDL_Rect rect, SDL_Renderer* renderer, SDL_Texture* source);

		int main(int argc, const char* argv[])
		{

			SDL_Init(SDL_INIT_VIDEO);

			IMG_Init(IMG_INIT_PNG);
			SDL_Surface* surface = IMG_Load("test.png");
			SDL_Renderer* renderer = SDL_CreateSoftwareRenderer(surface);

			SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
			SDL_Rect frame_rect = { 189, 243,115, 50 };
			SDL_Texture* tex_clip = clipTexture(frame_rect, renderer, texture);

			save_texture("test1.png", renderer, tex_clip);

			SDL_FreeSurface(surface);

			return 0;
		}

		// return a new texture that is a part of the original texture.

		SDL_Texture* clipText(SDL_Rect rect, SDL_Renderer* renderer, SDL_Texture* source)
		{
			SDL_Texture* result = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888,
				SDL_TEXTUREACCESS_TARGET, rect.w, rect.h);
			SDL_SetRenderTarget(renderer, result);
			SDL_SetTextureBlendMode(source, SDL_BLENDMODE_NONE);
			SDL_RenderCopy(renderer, source, &rect, NULL);

			return result;
		}


		// save png to disk
		void save_text(const char* file_name, SDL_Renderer* renderer, SDL_Texture* texture)
		{
			int width, height;
			SDL_QueryTexture(texture, NULL, NULL, &width, &height);

			Uint32 rmask, gmask, bmask, amask;
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
			rmask = 0xff000000;
			gmask = 0x00ff0000;
			bmask = 0x0000ff00;
			amask = 0x000000ff;
#else
			rmask = 0x000000ff;
			gmask = 0x0000ff00;
			bmask = 0x00ff0000;
			amask = 0xff000000;
#endif

			SDL_Surface* surface = SDL_CreateRGBSurface(0, width, height, 32, rmask, gmask, bmask, amask);

			SDL_RenderReadPixels(renderer, NULL, surface->format->format, surface->pixels, surface->pitch);
			IMG_SavePNG(surface, file_name);
			SDL_FreeSurface(surface);
		}

		void DrawSprite(/*const char* Filename,*/int X, int Y, int W, int H, double angle = 0.0) {// give the filepath and the start x,y position and the size on the screen
			SDL_Texture* txt;
			if ((txt = sheetmanager->getSheet(currentImage, true)) == nullptr) 
				sheetmanager->addspritesheet(currentImage);
			
			//DrawSprite(X, Y, W, H, angle);
			SDL_Rect rect{};
			rect.x = X;
			rect.y = Y;
			rect.w = W;
			rect.h = H;

			SDL_Point center = { W / 2, H / 2 }; // rotation center is the center of the sprite

			SDL_RenderCopyEx(renderer, txt, NULL, &rect, angle, &center, SDL_FLIP_NONE);
			//SDL_RenderCopy(renderer, txt, NULL, &rect);
		}
		
		void SwitchImage(const char* newImage) 
		{
			currentImage = newImage;
		}

		void DrawSpriteFromSheet(/*const char* Sheetname,*/ SDL_Rect* PosAndSize, SDL_Rect* SpritePosAndSize) {
			SDL_Texture* txt{};
			if (sheetmanager->getSheet(currentImage, true)) {
				txt = sheetmanager->getSheet(currentImage, true);
			}
			else {
				sheetmanager->addspritesheet(currentImage);
				DrawSpriteFromSheet(PosAndSize, SpritePosAndSize);
			}

			SDL_RenderCopy(renderer, txt, PosAndSize, SpritePosAndSize);

		}

		SDL_Renderer* GetRenderer() 
		{
			return renderer;
		}

		void FinishRender()
		{
			SDL_RenderPresent(renderer);
		}
	};
}