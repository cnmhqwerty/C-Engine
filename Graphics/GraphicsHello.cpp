#include "stdafx.h"
#include "SheetManager.h"
#include <iostream>
#include <fstream>
#include <SDL.h>
#include "SDL2_Image\include\SDL_image.h"

#include <string>
#include <vector>
// placeholder file with a single function which says hello

namespace Graphics
{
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

    /*void DrawSprite(const char spritesheetname)
    {
        sprite = IMG_Load(spritesheetname);
    }*/

    /*void Manageimages()
    {
        sprite = SDL_CreateTextureFromSurface(renderer, images[0]);

    }*/

    void AddSheet(std::string FileName, bool isSpriteSheet) 
    {
        if (isSpriteSheet) 
        {
            if (sheetmanager->addspritesheet(FileName) == 0) {
                std::cout << "SpriteSheet already exists" << std::endl;
            }
            else {
                std::cout << "SpriteSheet " + FileName + " added" << std::endl;
            }
        }
        else 
        {
            if (sheetmanager->addtexturesheet(FileName) == 0) {
                std::cout << "textureSheet already exists" << std::endl;
            }
            else {
                std::cout << "textureSheet " + FileName + " added" << std::endl;
            }
        }
    }

    void InitWindow(int Height, int Width) 
    {
        SDL_Init(SDL_INIT_EVERYTHING);
        IMG_Init(IMG_INIT_PNG);
        window = SDL_CreateWindow("Hello SDL", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, Width, Height, 0);
        renderer = SDL_CreateRenderer(window, NULL, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    }

    void UpdateWindow() //where graphics loop will go
    {
        SDL_RenderClear(renderer);
        //SDL_RenderCopy(renderer, sprite, NULL, NULL);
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
        sheetmanager = new SheetManager();
        std::cout << "hello from graphics kunish!" << std::endl;
        std::cout << "hello from graphics tom austin" << std::endl;
        std::cout << "hello from graphics michal" << std::endl;
        std::cout << "hello from graphics hamzah" << std::endl;
        std::cout << "hello from graphics shawn" << std::endl;
        std::cout << "hello from graphics team member 6" << std::endl;
        InitWindow(480,600);
        AddSheet("TestSheet.png", false);
        while (1)
        {
            UpdateWindow();
        }
	}
}