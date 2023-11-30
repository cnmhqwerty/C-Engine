#include "UIComponent.h"
#include "stdafx.h"
#include <iostream>
UI::UIComponent::UIComponent(SDL_Renderer* Renderer, SDL_Color colour, SDL_Rect PosFromImage, SDL_Rect PosOnScreen, const char* fontname, int size, string text) : renderer(Renderer), Text(text), Size(size), Colour(colour), ImagePos(PosFromImage), ScreenPos(PosOnScreen)
{
	font = TTF_OpenFont(fontname, size);
}

void UI::UIComponent::Start() {
	DrawText();
}

void UI::UIComponent::Update() 
{

}

void UI::UIComponent::SetAnchor(int xcoord, int ycoord)
{
	anchor.x = xcoord;
	anchor.y = ycoord;
}

void UI::UIComponent::DrawText()
{
	surface = TTF_RenderText_Solid(font, "is this text working?", Colour);
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_RenderCopy(renderer, texture, &ImagePos, &ScreenPos);
	SDL_FreeSurface(surface);
	SDL_free(texture);
}
