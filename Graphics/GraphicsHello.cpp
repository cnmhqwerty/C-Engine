#include "stdafx.h"
#include <iostream>
#include <fstream>
#include <SDL.h>
#include "SDL2_Image\include\SDL_image.h"
#include <string>
#include <vector>
// placeholder file with a single function which says hello

namespace Graphics
{
	std::fstream spriteSheetname, textureSheetname;
	SDL_Window* window = NULL;
	SDL_Renderer* renderer = NULL;
	SDL_Texture* sprite;

	struct Image 
	{
		SDL_Texture* texture;
		int width;
		int height;
		SDL_Rect sourceRect;
		//trying to hover over a selected tile
		bool isSelected;
		//for tiles on the image
		int numRows;
		int numColumns;
		int selectedTileX;
		int selectedTileY;
	};

	std::vector<Image> imageArray;

	//for getting the image in and declaring the tile variables
	bool loadImage(const char* filename, int tileWidth, int tileHeight, int numRows, int numColumns) 
	{
		SDL_Surface* surface = IMG_Load(filename);
		if (surface == nullptr) 
		{
			return false;  // failed to load image
		}

		SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
		SDL_FreeSurface(surface);

		if (texture == nullptr) 
		{
			return false;  // failed to create texture
		}

		int width, height;
		SDL_QueryTexture(texture, nullptr, nullptr, &width, &height);

		Image image;
		image.texture = texture;
		image.width = tileWidth;
		image.height = tileHeight;
		image.numRows = numRows;
		image.numColumns = numColumns;
		image.selectedTileX = -1; // No tile selected initially
		image.selectedTileY = -1; // No tile selected initially
		imageArray.push_back(image);
		return true;
	}
	void HandleMouseHover(int mouseX, int mouseY)
	{
		for (Image& image : imageArray)
		{
			int tileX = mouseX / image.width;
			int tileY = mouseY / image.height;

			if (tileX >= 0 && tileX < image.numColumns && tileY >= 0 && tileY < image.numRows) 
			{
				image.selectedTileX = tileX;
				image.selectedTileY = tileY;
			}
			else 
			{
				// Clear selection when the mouse is not over a tile.
				image.selectedTileX = -1;
				image.selectedTileY = -1;
			}
		}
	}

	void Sprite()//will need Texture() first 
	{
		//take a texture and create multiple instances of it
	}

	void AddSheet(std::string FileName, bool isSpriteSheet)
	{
		if (isSpriteSheet)
		{
			spriteSheetname = std::fstream(FileName);
		}
		else
		{
			textureSheetname = std::fstream(FileName);
		}
	}

	void InitWindow(int Height, int Width)
	{
		SDL_Init(SDL_INIT_EVERYTHING);
		window = SDL_CreateWindow("Hello SDL", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, Width, Height, 0);
		renderer = SDL_CreateRenderer(window, NULL, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
	}

	void UpdateWindow() //where graphics loop will go
	{
		SDL_RenderClear(renderer);
		for (Image& image : imageArray) {
			SDL_Rect destinationRect = { 0, 0, image.width, image.height };

			if (image.selectedTileX != -1 && image.selectedTileY != -1) 
			{
				int selectedTileX = image.selectedTileX * image.width;
				int selectedTileY = image.selectedTileY * image.height;
				image.sourceRect = { selectedTileX, selectedTileY, image.width, image.height };
				//attempting to draw a blakc border around the selected tile
				SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
				SDL_Rect borderRect = { selectedTileX, selectedTileY, image.width, image.height };
				SDL_RenderDrawRect(renderer, &borderRect);
			}

			SDL_RenderCopy(renderer, image.texture, &image.sourceRect, &destinationRect);
		}
		//SDL_RenderCopy(renderer, image, NULL, NULL); -causes compile error
		SDL_RenderPresent(renderer);
	}

	void QuitWIndow()
	{
		SDL_DestroyRenderer(renderer);
		SDL_DestroyWindow(window);
		SDL_Quit();
	}

	void GraphicsHello()
	{
		InitWindow(600, 800);
		loadImage("../Graphics/Images/image1.png", 50, 50, 10, 10);
		while (1)
		{
			SDL_Event event;
			while (SDL_PollEvent(&event)) 
			{
				if (event.type == SDL_MOUSEMOTION) 
				{
					int mouseX, mouseY;
					SDL_GetMouseState(&mouseX, &mouseY);
					HandleMouseHover(mouseX, mouseY);
				}
			}

			AddSheet("TestSheet.png", false);
			UpdateWindow();
		}
	}
}