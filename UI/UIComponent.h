#pragma once
#include "../Runtime/Component.h"
#include "../Graphics/graphics.h"
#include "stdafx.h"
#include <SDL_pixels.h>
#include <SDL_render.h>
#include <SDL_ttf.h>
#include <vector>
#include <string>
#include <graphics.h>

namespace UI
{
	class UITextComponent : public Runtime::Component
	{
	private:
		
	public:
		bool Quit;
		int Width;
		vector<float> RGBColour;
		int FontSize;
		int FontStyle;
		int OffsetX;
		int OffsetY;
		string TextToDraw;
		const char* FontName;
		SDL_Color Colour;
		SDL_Rect MessageRect;
		SDL_Renderer* renderer;
		TTF_Font* Font;
		Graphics::Graphics* graphics = new Graphics::Graphics(800, 600);
		virtual ~UITextComponent() {}
		UITextComponent(uint32_t ownerid, std::string TextToDraw, const char* FontName, vector<float>RGBcolour, int FontStyle, int x, int y);
		UITextComponent(uint32_t ownerID);

		void DrawText();
		void Start() override {}
		void Update() override {}

		Runtime::Component* DuplicateComponent(uint32_t id) override
		{
			UITextComponent* newComp = new UITextComponent(id, TextToDraw, FontName, RGBColour, FontStyle, MessageRect.x, MessageRect.y);
			return nullptr;
		}
			//TTF_SetFontStyle(font, TTF_STYLE_STRIKETHROUGH);
			//Graphics::Graphics* graphics = new Graphics::Graphics(800, Width);
			// this is the color in rgb format,
			// maxing out all would give you the color white,
			// and it will be your text's color

			/*if (ColourChoice == 1) {
				Colour = { 255, 255, 255 };
			}
			else if (ColourChoice == 2) {
				Colour = { 255, 0, 0 };
			}
			else if (ColourChoice == 3) {
				Colour = { 0, 255, 0 };
			}
			else {
				Colour = { 0, 0, 255 };
			}

				No application of a certain style

				TTF_STYLE_BOLD
				Set a bold style

				TTF_STYLE_ITALIC
				Set letters in italics

				TTF_STYLE_UNDERLINE
				Have the text underlined

				TTF_STYLE_STRIKETHROUGH
				Have the text stroken through

			
			SDL_Surface* surfaceMessage = nullptr;

			if (FontChoice == 1)
			{
				surfaceMessage = TTF_RenderText_Blended_Wrapped(font, textToDraw.c_str(), Colour, 800);
			}
			else
			{
				surfaceMessage = TTF_RenderText_Blended_Wrapped(font2, textToDraw.c_str(), Colour, 800);
			}

			
			// as TTF_RenderText_Solid could only be used on
		    // SDL_Surface then you have to create the surface first
			// now you can convert it into a texture
			SDL_Texture* Message = SDL_CreateTextureFromSurface(graphics->GetRenderer(), surfaceMessage);

			while (!quit)
			{
				graphics->StartRender();

				int max_width, max_height;
				SDL_GetWindowSize(graphics->GetWindow(), &max_width, &max_height);


				SDL_Rect Message_rect; //create a rect
				Message_rect.w = 1950; // controls the width of the rect
				Message_rect.h = 1950; // controls the height of the rect

				TTF_SizeText(font, textToDraw.c_str(), &Message_rect.w, &Message_rect.h);

				//SDL_Point topLeft = { 0,0 }; //anchors to top left
				//SDL_Point topRight = { max_width,Message_rect.h };//anchors to top right
				//SDL_Point bottomLeft = { Message_rect.w,max_height };//anchors to bottom left
				//SDL_Point bottomRight = { max_width,max_height };// anchors to bottom right

				SDL_Point anchor = { 0 };
				if (AnchorChoice == 1) {
					anchor = { Message_rect.w,Message_rect.h }; //anchors to top left
				}
				else if (AnchorChoice == 2) {
					anchor = { max_width,Message_rect.h };//anchors to top right
				}
				else if (AnchorChoice == 3) {
					anchor = { Message_rect.w,max_height };//anchors to bottom left
				}
				else {
					anchor = { max_width,max_height };// anchors to bottom right
				}

				Message_rect.x = (anchor.x - OffsetChoiceX) - Message_rect.w;  //controls the rect's x coordinate
				Message_rect.y = (anchor.y - OffsetChoiceY) - Message_rect.h;  // controls the rect's y coordinte

				// (0,0) is on the top left of the window/screen,
				// think a rect as the text's box,
				// that way it would be very simple to understand

				// Now since it's a texture, you have to put RenderCopy
				// in your game loop area, the area where the whole code executes

				// you put the renderer's name first, the Message,
				// the crop size (you can ignore this if you don't want
				// to dabble with cropping), and the rect which is the size
				// and coordinate of your texture



				SDL_RenderCopy(graphics->GetRenderer(), Message, NULL, &Message_rect);

				graphics->FinishRender();

				SDL_Event e;
				while (SDL_PollEvent(&e))
				{
					if (e.type == SDL_QUIT) {
						quit = true;
					}
				}

			}
			// Don't forget to free your surface and texture
			SDL_DestroyTexture(Message);
			delete graphics;
			SDL_FreeSurface(surfaceMessage);*/
	};
}