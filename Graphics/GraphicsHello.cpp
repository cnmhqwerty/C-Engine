#include "stdafx.h"
#include "SheetManager.h"
#include <iostream>
#include <fstream>
#include <SDL.h>
#include "SDL2_Image\include\SDL_image.h"
#include <string>
#include <vector>
#include "graphics.h"

// placeholder file with a single function which says hello


namespace Graphics
{
	void GraphicsHello()
	{
		Graphics* pGraphics = new Graphics(800, 600);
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

		std::vector<std::string> chickenWalkPaths = {
			"../Graphics/Chicken/ChickenWalk/tile0.png",
			"../Graphics/Chicken/ChickenWalk/tile1.png",
			"../Graphics/Chicken/ChickenWalk/tile2.png",
			"../Graphics/Chicken/ChickenWalk/tile3.png",
			"../Graphics/Chicken/ChickenWalk/tile4.png",
			"../Graphics/Chicken/ChickenWalk/tile5.png",
		};
		std::vector<std::string> chickenIdlePaths = {
			"../Graphics/Chicken/ChickenIdle/tile0.png",
			"../Graphics/Chicken/ChickenIdle/tile1.png",
			"../Graphics/Chicken/ChickenIdle/tile2.png",
			"../Graphics/Chicken/ChickenIdle/tile3.png",
			"../Graphics/Chicken/ChickenIdle/tile4.png",
			"../Graphics/Chicken/ChickenIdle/tile5.png",
		};
		/* this only works with iso c++17 as standard language and include filesystem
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
			pGraphics->DrawSprite("../Graphics/Images/image1.png", x, y, 150, 150, angle);
			pGraphics->DrawSpriteFromSheet("../Graphics/Images/image1.png", spritelocation, spritedestination);
			pGraphics->DrawAnim(300, 100, 150, 150, angle);
			pGraphics->Animation(chickenIdlePaths);
			pGraphics->FinishRender();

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
						pGraphics->SwitchImage(imagePaths);
						break;
					case SDLK_w:
						//switch to walk
						pGraphics->Animation(chickenWalkPaths);
						break;
					}
				}
			}
		}
	}
}