#pragma once
#include "stdafx.h"
#include <vector>
#include "../Runtime/Component.h"
#include "../Runtime/TransformComponent.h"
#include "SDL2_Image/include/SDL_image.h"
#include "SheetManager.h"
#include "Graphics.h"
namespace Graphics 
{
	class SpriteRenderComponent : public Runtime::Component 
	{
	private:
		vector<SDL_Rect> AnimationFrames;
		SDL_Renderer* renderer;
		SDL_Rect StartRect, DestinationRect, SourceRect;
		SDL_Rect* SpritePosAndSize;
		double angle;
		SDL_Texture* txt;
		int currentframe = 1, framecounter, framespeed;
		const std::vector<SDL_Rect> animationFrames;
	public:
		// Setter
		void SetRenderer(SDL_Renderer* rend) { renderer = rend; }
		void SetTexture();// { txt = pGraphics->sheetmanager->getSheet(TextureName.c_str(), true); }
		//void SetTexture() { txt = pGraphics->sheetmanager->getSheet(TextureName.c_str(), true); }

		float w, h; // width and height on screen, can be affected by object scale.
		string TextureName;
		SpriteRenderComponent(Graphics* graphics, std::string textureName, float w, float h) : w(w), h(h), TextureName(textureName)
		{
			graphics->sheetmanager->addspritesheet(TextureName.c_str());
			txt = graphics->sheetmanager->getSheet(TextureName.c_str(), true);
			renderer = graphics->GetRenderer();
		}
		
		/*constexpr uint32_t flagVisible = (1 << 0);
		constexpr uint32_t flagMarkForDelete = (1 << 1);

		uint32_t flags = 0;

		flags = flags | flagVisible;
		flags = flags & ~flagVisible;
		*/
		// or... look into bitfields

			
		inline bool operator< (SpriteRenderComponent* rhs);
		inline bool operator> (SpriteRenderComponent* rhs) { return rhs < this; }
		inline bool operator<=(SpriteRenderComponent* rhs) { return !(this > rhs); }
		inline bool operator>=(SpriteRenderComponent* rhs) { return !(this < rhs); }


		SpriteRenderComponent()
		{
			w = 1.0f;
			h = 1.0f;
		}

		SpriteRenderComponent(string animationFilename, const std::vector<SDL_Rect>& animationFrames, SDL_Rect DestinationRect, int& frameCounter, int& frameSpeed) : AnimationFrames(animationFrames), DestinationRect(DestinationRect) {
			TextureName = animationFilename;
			framecounter = frameCounter;
			framespeed = frameSpeed;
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
			newComp->TextureName = TextureName;
			return static_cast<Runtime::Component*>(newComp);
		}
//		void SetPosOnImage(int x, int y, int width, int height);
		void SetPosOnScreen(float x, float y, float xScale, float yScale);
		void SetAngle(double Angle);
		void PrepareTexture();
		void DrawSprite(bool isViewer);
		SDL_Rect GetDestinationRect();

		void DrawAnimation();
		void CycleAnimation();
	};
}