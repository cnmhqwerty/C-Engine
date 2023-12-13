#include "UIComponent.h"

UI::UITextComponent::UITextComponent(UI* pUI, std::string TexttoDraw, const char* FontLocation, vector<float>RGBcolour, int FontStyle) {
	renderer = pUI->GetRenderer();
	textToDraw = TexttoDraw;
	RGBColour = RGBcolour;
	Font = TTF_OpenFont(FontLocation, FontSize);
}

void UI::UITextComponent::DrawText()
{
}
