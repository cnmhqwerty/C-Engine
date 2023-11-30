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
		SDL_Surface* surface;
		SDL_Texture* texture;
		SDL_Color Colour;
		SDL_Rect ImagePos, ScreenPos;
		string Text;
		SDL_Point anchor;
		TTF_Font* font;
		int Size;
	public:
		UIComponent(SDL_Renderer* Renderer, SDL_Color colour, SDL_Rect PosFromImage, SDL_Rect PosOnScreen, const char* fontname, int size, string text);
		void Start();
		void Update();
		void SetAnchor(int xcoord, int ycoord);
		void DrawText();
	};
}