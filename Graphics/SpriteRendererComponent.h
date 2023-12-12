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
		SDL_Texture* m_texture;
		int currentframe = 1, framecounter, framespeed;
		const std::vector<SDL_Rect> animationFrames;
		string m_textureName;
	public:
		// Getters
		std::string GetTextureName() { return m_textureName; }
		// Setters
		void SetRenderer(SDL_Renderer* rend) { renderer = rend; }
		void SetTextureName(std::string name);
		void SetTexture();// { txt = pGraphics->sheetmanager->getSheet(TextureName.c_str(), true); }
		//void SetTexture() { txt = pGraphics->sheetmanager->getSheet(TextureName.c_str(), true); }

		float w, h; // width and height on screen, can be affected by object scale.
		SpriteRenderComponent(uint32_t ownerID, Graphics* graphics, std::string textureName, float w, float h) : Component(ownerID), w(w), h(h), m_textureName(textureName)
		{
			graphics->sheetmanager->addspritesheet(m_textureName.c_str());
			m_texture = graphics->sheetmanager->getSheet(m_textureName.c_str(), true);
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

		SpriteRenderComponent(uint32_t ownerID);
		//SpriteRenderComponent(uint32_t ownerID) : Component(ownerID)
		//{
		//	w = 1.0f;
		//	h = 1.0f;
		//	renderer = Runtime::EngineRuntime::GetGraphics()->GetRenderer();
		//}

		SpriteRenderComponent(uint32_t ownerID, string animationFilename, const std::vector<SDL_Rect>& animationFrames, SDL_Rect DestinationRect, int& frameCounter, int& frameSpeed) : Component(ownerID), AnimationFrames(animationFrames), DestinationRect(DestinationRect) {
			m_textureName = animationFilename;
			framecounter = frameCounter;
			framespeed = frameSpeed;
		}

		void Start() override;
		void Update() override;
		Runtime::Component* DuplicateComponent(uint32_t id) override
		{
			SpriteRenderComponent* newComp = new SpriteRenderComponent(id);
			newComp->renderer = renderer;
			newComp->m_texture = m_texture;
			newComp->w = w;
			newComp->h = h;
			newComp->m_textureName = m_textureName;
			return static_cast<Runtime::Component*>(newComp);
		}
//		void SetPosOnImage(int x, int y, int width, int height);
		void SetPosOnScreen(float x, float y, float xScale, float yScale);
		void SetAngle(double Angle);
		void PrepareTexture();
		void DrawSprite();
		SDL_Rect GetDestinationRect();

		void DrawAnimation();
		void CycleAnimation();
	};
}