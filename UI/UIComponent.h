#pragma once
#include "../Runtime/Component.h"
#include "stdafx.h"
#include <SDL_pixels.h>
#include <SDL_render.h>
#include <SDL_ttf.h>

namespace UI
{
	class UITextComponent : public Runtime::Component
	{
	public:
		int FontSize;
		int FontChoice;
			//cout << "(1) Pixel,(2) Cheese: ";
		int ColourChoice;
			//cout << "(1) White,(2) Red,(3) Green,(4) Blue: ";
		int AnchorChoice;
			//cout << "(1)Top Left,(2)Top Right,(3)Bottom Left,(4)Bottom Right: ";
		int OffsetChoiceX;
			//cout << "Anchor X Offset? ";
		int OffsetChoiceY;
			//cout << "Anchor Y Offset? ";
		string textToDraw;
			//cout << "Text to display? ";
		//getline(cin, textToDraw);
		//getline(cin, textToDraw);
		bool quit;
		int Width;
		SDL_Color Colour;
		SDL_Renderer* renderer;

		virtual ~UITextComponent() {}
		UITextComponent()
		{
			TTF_Init();
			TTF_Font* font = TTF_OpenFont("fonts\\Pixel Font.ttf", FontSize);
			TTF_Font* font2 = TTF_OpenFont("fonts\\MouldyCheese.ttf", FontSize);
			FontSize = 15;
			FontChoice = 1;
			//cout << "(1) Pixel,(2) Cheese: ";

			ColourChoice = 1;
			//cout << "(1) White,(2) Red,(3) Green,(4) Blue: ";

			AnchorChoice = 1;
			//cout << "(1)Top Left,(2)Top Right,(3)Bottom Left,(4)Bottom Right: ";

			OffsetChoiceX = 0;
			//cout << "Anchor X Offset? ";

			OffsetChoiceY = 0;
			//cout << "Anchor Y Offset? ";

			textToDraw = "";

			//cout << "Text to display? ";
			//getline(cin, textToDraw);
			//getline(cin, textToDraw);

			quit = false;

			Width = 800;

			SDL_Color Colour = { 0, 0, 0 };

			SDL_Renderer* renderer = NULL;
		}
		//int x, y;
		void UIComponent()
		{

			//Graphics::Graphics* graphics = new Graphics::Graphics(800, Width);
			//TTF_SetFontStyle(font, TTF_STYLE_STRIKETHROUGH);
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
				surfaceMessage = TTF_RenderText_Blended_Wrapped(font, textToDraw.c_str(), Colour, 800);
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
			SDL_FreeSurface(surfaceMessage);
			*/
		}

		void Start() override {}
		void Update() override {}
		Runtime::Component* DuplicateComponent(uint32_t id) override
		{
			UITextComponent* newComp = new UITextComponent();
			return static_cast<Runtime::Component*>(newComp);
		}
	};
}