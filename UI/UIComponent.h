#pragma once
#include "stdafx.h"
#include "../Runtime/Component.h"
#include "../Graphics/SDL2_Image/include/SDL_image.h"
#include "SDL_ttf.h"
namespace UI
{
	class UIComponent : Runtime::Component
	{
	private:
		SDL_Renderer* renderer;
		SDL_Point anchor;
		TTF_Font* font;
	public:
		void Start(SDL_Renderer* Renderer);
		void Update();
		void SelectFont(const char* fontName, int size);
		void SetAnchor(int xcoord, int ycoord);
	};
}