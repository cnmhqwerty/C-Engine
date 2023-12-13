#include "UIComponent.h"

UI::UITextComponent::UITextComponent(uint32_t ownerID, std::string TexttoDraw, const char* FontLocation, vector<float>RGBcolour, int FontStyle, int x, int y) : Component(ownerID)
{
	renderer = graphics->GetRenderer();
	TextToDraw = TexttoDraw;
	RGBColour = RGBcolour;
	Font = TTF_OpenFont(FontLocation, FontSize);

}

UI::UITextComponent::UITextComponent(uint32_t ownerID) : Component(ownerID)
{
	renderer = graphics->GetRenderer();
	TextToDraw = "Hello World";
	FontSize = 10;
	Font = TTF_OpenFont("fonts\\Pixel Font.ttf", FontSize);
	MessageRect.x = 0;
	MessageRect.y = 0;
}

void UI::UITextComponent::DrawText()
{
	SDL_Surface* surfacemessage = nullptr;
	surfacemessage = TTF_RenderText_Blended_Wrapped(Font, TextToDraw.c_str(), Colour, 800);
	SDL_Texture* Message = SDL_CreateTextureFromSurface(graphics->GetRenderer(), surfacemessage);
	SDL_RenderCopy(graphics->GetRenderer(), Message, NULL, &MessageRect);
}
