#include "UIComponent.h"
#include "stdafx.h"
#include <iostream>
void UI::UIComponent::Start(SDL_Renderer* Renderer)
{
	renderer = Renderer;
}

void UI::UIComponent::Update() 
{

}

void UI::UIComponent::SelectFont(const char* fontPath, int size)
{
	if (font = TTF_OpenFont(fontPath, size)) {
		std::cout << "Loaded font" << std::endl;
	}
}

void UI::UIComponent::SetAnchor(int xcoord, int ycoord)
{

}
