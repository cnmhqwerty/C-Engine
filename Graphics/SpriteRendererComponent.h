#pragma once
#include "stdafx.h"
#include "../Runtime/Component.h"
#include "SDL2_Image/include/SDL_image.h"
#include "SheetManager.h"
#include "Graphics.h"
namespace Graphics 
{
	class SpriteRenderComponent : Runtime::Component 
	{
	private:
		SDL_Renderer* renderer;
		SDL_Rect StartRect, DestinationRect;
		double angle;
		SDL_Texture* txt;
	public:
		SpriteRenderComponent(Graphics* graphics, std::string textureName)
		{
			graphics->sheetmanager->addspritesheet(textureName.c_str());
			txt = graphics->sheetmanager->getSheet(textureName.c_str(), true);
			renderer = graphics->GetRenderer();
		}
		void Start();
		void Update();
//		void SetPosOnImage(int x, int y, int width, int height);
		void SetPosOnScreen(int x, int y, int width, int height);
		void SetAngle(double Angle);
		void DrawSprite();
	};
}