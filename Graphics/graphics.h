#pragma once
#define SDL_MAIN_HANDLED

#include <SDL.h>
#include "SheetManager.h"
#include <vector>
#include <iostream>

// main header file for the graphics library which exposes the API for the graphics system
namespace Graphics
{
	void GraphicsHello(); // placeholder

	class Graphics
	{

		friend class SpriteRenderComponent;
		bool dockSceneView; 
		int windowW, windowH;
		SDL_Window* window = NULL;
		SDL_Renderer* renderer = NULL;
		SheetManager* sheetmanager;

		// Scene Viewer
		SDL_Window* sceneViewerWindow = NULL;
		SDL_Renderer* sceneViewerRenderer = NULL;
		SheetManager* sceneSheetManager = NULL;

		const char* currentImage;
		const char* currentAnimation;

		void InitWindow(int Width, int Height)
		{
			SDL_Init(SDL_INIT_EVERYTHING);
			window = SDL_CreateWindow("Game Viewer", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, Width, Height, SDL_WINDOW_RESIZABLE);
			renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
			sheetmanager = new SheetManager(renderer);
			int imgFlags = IMG_INIT_PNG | IMG_INIT_JPG;
			IMG_Init(imgFlags);

			// Scene viewer properties
			sceneViewerWindow = SDL_CreateWindow("Scene Viewer", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, Width, Height, SDL_WINDOW_RESIZABLE);
			sceneViewerRenderer = SDL_CreateRenderer(sceneViewerWindow, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

			sceneSheetManager = new SheetManager(sceneViewerRenderer);
			SDL_RenderClear(sceneViewerRenderer);
			SDL_RenderPresent(sceneViewerRenderer);
		}
	public:
		Graphics(int w, int h)
		{
			InitWindow(w, h);
			windowW = w;
			windowH = h;
			currentImage = "../Graphics/Images/image1.png"; //for now the first image we had before
			currentAnimation = "../Graphics/Chicken/tile0.png";
		}

		void HideGraphicsWindow() {
			// Hide graphics window
			SDL_HideWindow(window);
		}
		void ShowGraphicsWindow() {
			// Display graphics window
			SDL_ShowWindow(window);
		}
		void SetGraphicsWindowTitle(std::string newTitle) { SDL_SetWindowTitle(window, newTitle.c_str()); }

		void AddSheet(const char* FileName, bool IsSpriteSheet) {//give the filepath and define if its a spritesheet
			if (FileName) {
				sheetmanager->addspritesheet(FileName);
			}
			else {
				sheetmanager->addtexturesheet(FileName);
			}
			if (currentAnimation) {
				sheetmanager->addanimsheet(currentAnimation);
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

#pragma region Scene Viewer Window
		void StartViewerRender()
		{
			SDL_RenderClear(sceneViewerRenderer);
		}

		void DrawSpriteOnViewer(const char* Filename, int X, int Y, int W, int H, double angle = 0.0) {// give the filepath and the start x,y position and the size on the screen
			SDL_Texture* txt;
			if ((txt = sceneSheetManager->getSheet(Filename, true)) == nullptr)
				sceneSheetManager->addspritesheet(Filename);

			//DrawSprite(X, Y, W, H, angle);
			SDL_Rect rect{};
			rect.x = X;
			rect.y = Y;
			rect.w = W;
			rect.h = H;

			SDL_Point center = { W / 2, H / 2 }; // rotation center is the center of the sprite

			SDL_RenderCopyEx(sceneViewerRenderer, txt, NULL, &rect, angle, &center, SDL_FLIP_NONE);
			//SDL_RenderCopy(renderer, txt, NULL, &rect);
		}
		void FinishViewerRender()
		{
			SDL_RenderPresent(sceneViewerRenderer);
		}
#pragma endregion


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

		void DrawSprite(const char* Filename,int X, int Y, int W, int H, double angle = 0.0) {// give the filepath and the start x,y position and the size on the screen
			SDL_Texture* txt;
			if ((txt = sheetmanager->getSheet(Filename, true)) == nullptr)
				sheetmanager->addspritesheet(Filename);
			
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

		void DrawAnim(int X, int Y, int W, int H, double angle = 0.0) {
			SDL_Texture* txt;
			if ((txt = sheetmanager->getAnimSheet(currentAnimation, true)) == nullptr)
				sheetmanager->addanimsheet(currentAnimation);
			SDL_Rect rect{};
			rect.x = X;
			rect.y = Y;
			rect.w = W;
			rect.h = H;
			SDL_Point center = { W / 2, H / 2 }; // rotation center is the center of the sprite

			SDL_RenderCopyEx(renderer, txt, NULL, &rect, angle, &center, SDL_FLIP_NONE);
		}
		
		/*void SwitchImage(const char* newImage)
		{
			currentImage = newImage;
		}*/

		void SwitchImage(const std::vector<std::string>& imagePaths)
		{
			static size_t currentIndex = 0;

			if (!imagePaths.empty())
			{
				currentImage = imagePaths[currentIndex].c_str();
				currentIndex = (currentIndex + 1) % imagePaths.size();
			}
		}
		void Animation(const std::vector<std::string>& chickenPaths)
		{
			static size_t currentIndex = 0;

			if (!chickenPaths.empty())
			{
				SDL_Delay(70);
				currentAnimation = chickenPaths[currentIndex].c_str();
				currentIndex = (currentIndex + 1) % chickenPaths.size();
			}
		}

		void AnimFromSheet(const std::vector<SDL_Rect>& animationFrames, int& currentFrame, int& frameCounter, int frameSpeed) 
		{
			frameCounter++;

			if (frameCounter >= frameSpeed) 
			{
				currentFrame = (currentFrame + 1) % animationFrames.size();
				frameCounter = 0;
			}
		}

		void DrawAnimFromSheet(const char* Sheetname, const SDL_Rect& sourceRect, SDL_Rect* SpritePosAndSize) {
			SDL_Texture* txt{};
			if (sheetmanager->getSheet(Sheetname, true)) {
				txt = sheetmanager->getSheet(Sheetname, true);
			}
			else {
				sheetmanager->addspritesheet(Sheetname);
				DrawAnimFromSheet(Sheetname, sourceRect, SpritePosAndSize);
			}

			SDL_RenderCopy(renderer, txt, &sourceRect, SpritePosAndSize);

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

		void SetDockSceneView(bool dock) {
			dockSceneView = dock;
		}

		void UpdateWindowPos(int topLeftX, int topLeftY, int windowWidth, int windowHeight) {

			if (dockSceneView) {
				SDL_SetWindowPosition(sceneViewerWindow, topLeftX, topLeftY);
				SDL_SetWindowSize(sceneViewerWindow, windowWidth, windowHeight);
				SDL_SetWindowBordered(sceneViewerWindow, SDL_FALSE);
				SDL_SetWindowAlwaysOnTop(sceneViewerWindow, SDL_TRUE);
			}
			else {
				SDL_SetWindowBordered(sceneViewerWindow, SDL_TRUE);
				SDL_SetWindowAlwaysOnTop(sceneViewerWindow, SDL_FALSE);
			}

			//pp pp

			int tempX;
			int tempY;
			SDL_GetWindowPosition(sceneViewerWindow, &tempX, &tempY);
			//std::cout << tempX << " || " << tempY << std::endl;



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