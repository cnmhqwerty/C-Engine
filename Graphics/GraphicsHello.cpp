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
    
    struct Image {
        SDL_Texture* texture;
        int width;
        int height;
    };

    std::vector<Image> imageArray;

    bool loadImage(const char* filename) {
        SDL_Surface* surface = IMG_Load(filename);
        if (surface == nullptr) {
            return false;  // failed to load image
        }

        SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);

        if (texture == nullptr) {
            return false;  // failed to create texture
        }

        int width, height;
        SDL_QueryTexture(texture, nullptr, nullptr, &width, &height);

        Image image;
        image.texture = texture;
        image.width = width;
        image.height = height;

        imageArray.push_back(image);

        return true;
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
        for (const Image& image : imageArray) {
            SDL_RenderCopy(renderer, image.texture, nullptr, nullptr);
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
        InitWindow(480,600);
        loadImage("../Graphics/Images/image1.png");
        while (1)
        {
            AddSheet("TestSheet.png", false);
            UpdateWindow();
        }
	}
}