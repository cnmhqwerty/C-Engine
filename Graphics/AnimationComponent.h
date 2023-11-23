#pragma once
#include "stdafx.h"
#include "../Runtime/Component.h"
#include "SDL2_Image/include/SDL_image.h"
#include "SheetManager.h"
#include "Graphics.h"
namespace Graphics 
{
	class AnimationComponent : Runtime::Component 
	{
	private:
		SDL_Renderer* renderer;
		SDL_Rect StartRect, DestinationRect;
		//double angle;
		SDL_Texture* txt;
	public:
		AnimationComponent(Graphics* graphics, const std::vector<std::string>& animPaths)
		{
			graphics->sheetmanager->addAnimsheet(textureName.c_str());
			txt = graphics->sheetmanager->getanimSheet(textureName.c_str(), true);
			renderer = graphics->GetRenderer();
		}
		void Start();
		void Update();
		//void SetPosOnScreen(int x, int y, int width, int height);
		//void SetAngle(double Angle);
		//void Animation(const std::vector<std::string>& animationPaths);
		//void DrawAnim();
	};
}