#include "stdafx.h"
#include <iostream>
#include <SDL3/SDL.h>


// placeholder file with a single function which says hello

namespace Graphics
{
    void Texture()//will need Manageimages() first
    {
        //load a texture from a tilesheet that can be represented on the screen
    }

    void Sprite()//will need Texture() first 
    {
        //take a texture and create multiple instances of it
    }

    void Manageimages() 
    {
    //create a cache to store tilesheets
    //will need to be able to store a new tilesheets and avoid duplicate tilesheets
    }

	void RunWindow()//create a temp gameloop until editor team has there own
	{
        const int WIDTH = 640;
        const int HEIGHT = 480;
        SDL_Window* window = NULL;
        SDL_Renderer* renderer = NULL;

        SDL_Init(SDL_INIT_VIDEO);
        window = SDL_CreateWindow("Hello SDL", WIDTH, HEIGHT, 0);
        renderer = SDL_CreateRenderer(window, NULL, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
	}
	void GraphicsHello()
	{
        std::cout << "hello from graphics kunish!" << std::endl;
        std::cout << "hello from graphics tom austin" << std::endl;
		std::cout << "hello from graphics michal" << std::endl;
        std::cout << "hello from graphics hamzah" << std::endl;
		std::cout << "hello from graphics shawn" << std::endl;
		std::cout << "hello from graphics team member 6" << std::endl;
        //RunWindow();
	}
}