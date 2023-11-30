#pragma once
#include "stdafx.h"
#include "../Runtime/Component.h"
#include "SDL2_Image/include/SDL_image.h"
#include "SheetManager.h"
#include "Graphics.h"
namespace Graphics 
{
	class SpriteRenderComponent : public Runtime::Component 
	{
	private:
		SDL_Renderer* renderer;
		SDL_Rect StartRect, DestinationRect;
		double angle;
		SDL_Texture* txt;
		SpriteRenderComponent() {} // only used by duplicate, keep private
	public:
		float w, h; // width and height on screen, can be affected by object scale.
		SpriteRenderComponent(Graphics* graphics, std::string textureName, float w, float h) : w(w), h(h)
		{
			
			graphics->sheetmanager->addspritesheet(textureName.c_str());
			txt = graphics->sheetmanager->getSheet(textureName.c_str(), true);
			renderer = graphics->GetRenderer();
		}
		SpriteRenderComponent(float w, float h) : w(w), h(h)
		{
		}
		void Start() override;
		void Update() override;
		Runtime::Component* DuplicateComponent(uint32_t id) override
		{
			SpriteRenderComponent* newComp = new SpriteRenderComponent();
			newComp->renderer = renderer;
			newComp->txt = txt;
			newComp->w = w;
			newComp->h = h;
			return static_cast<Runtime::Component*>(newComp);
		}
//		void SetPosOnImage(int x, int y, int width, int height);
		void SetPosOnScreen(float x, float y, float xScale, float yScale);
		void SetAngle(double Angle);
		void DrawSprite();
		SDL_Rect GetDestinationRect();
	};
}