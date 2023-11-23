#include "stdafx.h"

#include "SheetManager.h"
#include <iostream>
#include <fstream>
#include <SDL.h>
#include "SDL2_Image\include\SDL_image.h"
#include <string>
#include <vector>
#include "graphics.h"
#include <filesystem>

// placeholder file with a single function which says hello


namespace Graphics
{
	/*
    SDL_Window* window = NULL;
    SDL_Renderer* renderer = NULL;
    SDL_Texture* sprite;
    SheetManager* sheetmanager;
    std::vector<SDL_Surface*> images;
    
    void ManageImages() 
    {
        int imageIndex = 1;
        //putting images into array and loading
        std::string filename = "image" + std::to_string(imageIndex) + ".bmp";
        SDL_Surface* image = SDL_LoadBMP(filename.c_str());

        if (image) {
            images.push_back(image);
            imageIndex++;
        }
    }

    void AddSheet(const char* FileName, bool isSpriteSheet) 
    {
        if (isSpriteSheet) 
        {
            if (sheetmanager->addspritesheet(FileName) == 0) {
                std::cout << "SpriteSheet already exists" << std::endl;
            }
        }
        else 
        {
            if (sheetmanager->addtexturesheet(FileName) == 0) {
                std::cout << "textureSheet already exists" << std::endl;
            }
        }
    }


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
		image.selectedTileX = -1; //no tiles selected
		image.selectedTileY = -1;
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
				//if mouse is not over a tile then remove value
				image.selectedTileX = -1;
				image.selectedTileY = -1;
			}
		}
	}


	void InitWindow(int Height, int Width)
	{
		SDL_Init(SDL_INIT_EVERYTHING);
		sheetmanager = new SheetManager();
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
		SDL_RenderPresent(renderer);
	}

	void QuitWIndow()
	{
		SDL_DestroyRenderer(renderer);
		SDL_DestroyWindow(window);
		SDL_Quit();
	}
	*/

	void GraphicsHello()
	{
		Graphics* pGraphics = new Graphics(800, 600);
/*<<<<<<< Updated upstream
		pGraphics->AddSheet(/*"../Graphics/Images/image1.png", true);
=======
		pGraphics->AddSheet("../Graphics/Images/clouds.png", true);
		pGraphics->AddSheet("../Graphics/Images/minecraft.png", true);
>>>>>>> Stashed changes
*/
		float x, y, angle;
		x = 0; y = 0; angle = 0;
		//checked if user has clicked for the switch/case statement that rotates image
		bool clicked = false;

		std::vector<std::string> imagePaths = {
			"../Graphics/Images/image1.png",
			"../Graphics/Images/image2.png",
			"../Graphics/Images/minecraft.png",
			"../Graphics/Images/elephant.png",
			"../Graphics/Images/clouds.png",
		};

		/* this only works with iso c++17 as standard language
		std::vector<std::string> imagePaths;
		std::string folderPath = "../Graphics/Images/";
		for (const auto& entry : std::filesystem::directory_iterator(folderPath))
		{
			if (std::filesystem::is_regular_file(entry))
			{
				imagePaths.push_back(entry.path().string());
			}
		}*/

		while (1)
		{
			SDL_Event event;
			while (SDL_PollEvent(&event))
			{
				switch (event.type)
				{
				case SDL_MOUSEBUTTONDOWN:
					//check if user has clicked
					clicked = true;
					break;
				case SDL_MOUSEBUTTONUP:
					//check if user has let go
					clicked = false;
					break;
				case SDL_MOUSEMOTION:
					if (clicked)
					{
						//rotation angle based on mouse movement
						double angleIncrement = 0.1; //rotation speed
						angle += angleIncrement * (event.motion.xrel + event.motion.yrel);
					}
					break;
				case SDL_KEYDOWN:
					switch (event.key.keysym.sym) {
					case SDLK_e:
						//switch the image
						//pGraphics->SwitchImage("../Graphics/Images/image2.png");
						pGraphics->SwitchImage(imagePaths);
						break;
					}
				}
				
				SDL_Rect* spritelocation = new SDL_Rect{};
				SDL_Rect* spritedestination = new SDL_Rect{};
				spritelocation->x = 10;
				spritelocation->y = 10;
				spritelocation->h = 150;
				spritelocation->w = 150;
				spritedestination->x = 400;
				spritedestination->y = 300;
				spritedestination->h = 100;
				spritedestination->w = 200;
				pGraphics->StartRender();
				pGraphics->DrawSprite(/*"../Graphics/Images/image1.png"*/ x, y, 150, 150, angle);
				pGraphics->DrawSpriteFromSheet(/*"../Graphics/Images/image1.png",*/ spritelocation, spritedestination);
				pGraphics->FinishRender();
			}
			//pGraphics->FinishRender();
			/*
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
			*/
		}
	}
}