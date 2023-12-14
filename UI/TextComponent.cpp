#include "TextComponent.h"
#include "../Runtime/EngineRuntime.h"

UI::TextComponent::TextComponent(uint32_t ownerID, std::string textData, uint32_t fontSize, uint32_t fontStyle, std::string fontName, uint32_t posX, uint32_t posY, uint32_t width, uint32_t height)
	: Component(ownerID), m_textData(textData), m_fontSize(fontSize), m_fontStyle(fontStyle), m_fontName(fontName.c_str()), m_textTexture(nullptr), m_angle(0.0f), m_width(width), m_height(width), m_xPos(posX), m_yPos(posY)
{
	// Default colour
	m_textColour = { 255, 255, 255, 255};
	// Text rect
	m_textBoxRect.x = m_xPos;
	m_textBoxRect.y = m_yPos;
	m_textBoxRect.w = m_width;
	m_textBoxRect.h = m_height;

	RenderText();
}

UI::TextComponent::TextComponent(uint32_t ownerID)
	: Component(ownerID), m_textData("Text Box"), m_fontSize(32), m_fontStyle(0), m_fontName("fonts\\DefaultSans-Regular.ttf"), m_textTexture(nullptr), m_angle(0.0f), m_width(100), m_height(100), m_xPos(0), m_yPos(0)
{
	m_textBoxRect.x = m_xPos;
	m_textBoxRect.y = m_yPos;
	m_textBoxRect.w = m_width;
	m_textBoxRect.h = m_height;
	// Default colour
	m_textColour = { 255, 255, 255, 255};

	RenderText();
}

UI::TextComponent::~TextComponent()
{
	delete m_textTexture;
	delete m_textFont;
}

void UI::TextComponent::RenderText()
{
	TTF_Init();
	m_textFont = TTF_OpenFont(m_fontName, m_fontSize);
	//set font style
	if (m_fontStyle == 0) 
	{
		TTF_SetFontStyle(m_textFont, TTF_STYLE_NORMAL);
	}
	else if (m_fontStyle == 1)
	{
		TTF_SetFontStyle(m_textFont, TTF_STYLE_STRIKETHROUGH);
	}
	else if (m_fontStyle == 2)
	{
		TTF_SetFontStyle(m_textFont, TTF_STYLE_BOLD);
	}
	else if (m_fontStyle == 3)
	{
		TTF_SetFontStyle(m_textFont, TTF_STYLE_ITALIC);
	}
	else if (m_fontStyle == 4)
	{
		TTF_SetFontStyle(m_textFont, TTF_STYLE_UNDERLINE);
	}
	// Create image of text
	SDL_Surface* surfaceMessage = TTF_RenderText_Blended_Wrapped(m_textFont, m_textData.c_str(), m_textColour, 800);

	// Convert to texture that can be rendered on window
	m_textTexture = SDL_CreateTextureFromSurface(Runtime::EngineRuntime::GetGraphics()->GetRenderer(), surfaceMessage);
	//SDL_QueryTexture(m_textTexture, nullptr, nullptr, &m_textBoxRect.x, &m_textBoxRect.y);

	//SDL_RenderCopyEx(Runtime::EngineRuntime::GetGraphics()->GetRenderer(), m_textTexture, NULL, &m_textBoxRect, m_angle, &centerPoint, SDL_FLIP_NONE);
	Runtime::EngineRuntime::GetGraphics()->DrawTexture(m_textTexture, m_textBoxRect.x, m_textBoxRect.y, m_textBoxRect.w, m_textBoxRect.h, m_angle);

	// Free up memory
	SDL_FreeSurface(surfaceMessage);
	SDL_DestroyTexture(m_textTexture);
	TTF_CloseFont(m_textFont);
	TTF_Quit();
}

void UI::TextComponent::SetPosOnScreen(float x, float y, float xScale, float yScale)
{
	m_textBoxRect.x = m_xPos + x;
	m_textBoxRect.y = m_yPos + y;
	m_textBoxRect.w = m_width * xScale;
	m_textBoxRect.h = m_height * yScale;
}

void UI::TextComponent::SetAngle(float angle)
{
	m_angle = angle;
}

void UI::TextComponent::SetText(std::string text)
{
	m_textData = text;
}

void UI::TextComponent::SetTextSize(uint32_t size)
{
	m_fontSize = size;
}

void UI::TextComponent::SetFontStyle(uint32_t style)
{
	m_fontStyle = style;
}

void UI::TextComponent::SetFont(std::string FontName)
{
	filePath = FontName;
	m_textFont = TTF_OpenFont(FontName.c_str(), m_fontSize);
}

