#include "stdafx.h"
#include "Graphics.h"
#include <iostream>
#include <fstream>

#include <string>
#include <vector>
// placeholder file with a single function which says hello

namespace Graphics
{
    std::fstream spriteSheetname, textureSheetname;
    SDL_Window* window = NULL;
    SDL_Renderer* renderer = NULL;
    SDL_Texture* sprite;
    std::vector<SDL_Surface*> images;
    
    SDL_Renderer* GetRenderer() { return Graphics::renderer;  }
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

    void Sprite()//will need Texture() first 
    {
        //take a texture and create multiple instances of it
    }

    void Manageimages() 
    {
        sprite = SDL_CreateTextureFromSurface(renderer, images[0]);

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
        window = SDL_CreateWindow("Hello SDL", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 640, 480, SDL_WINDOW_RESIZABLE);
        renderer = SDL_CreateRenderer(window, NULL, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
        int windowWidth, windowHeight;
        SDL_GetWindowSize(window, &windowWidth, &windowHeight);
    }

    void StartRender()
    {
        SDL_RenderClear(renderer);
    }

    void EndRender()
    {
        SDL_RenderPresent(renderer);
    }

    void UpdateWindow() //where graphics loop will go
    {
        StartRender();
        EndRender();
        //SDL_RenderCopy(renderer, image, NULL, NULL); -causes compile error
    }

	void QuitWIndow()
	{
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
	}

    void InitGraphics()
    {
        InitWindow(480, 600);
    }
    void GraphicsHello()
    {
        std::cout << "hello from graphics kunish!" << std::endl;
        std::cout << "hello from graphics tom austin" << std::endl;
        std::cout << "hello from graphics michal" << std::endl;
        std::cout << "hello from graphics hamzah" << std::endl;
        std::cout << "hello from graphics shawn" << std::endl;
        std::cout << "hello from graphics team member 6" << std::endl;
        InitGraphics();
        while (1)
        {
            AddSheet("TestSheet.png", false);
            UpdateWindow();
        }
	}
}