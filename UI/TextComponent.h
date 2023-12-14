#pragma once
#include "stdafx.h"
#include "../Runtime/Component.h"
#include <SDL_Render.h>
#include <SDL_ttf.h>

namespace UI {
	struct TextComponent : public Runtime::Component {

		TextComponent(uint32_t ownerID, std::string textData, uint32_t fontSize, uint32_t fontStyle, std::string fontName, uint32_t posX, uint32_t posY, uint32_t width, uint32_t height);
		TextComponent(uint32_t ownerID);
		~TextComponent();

		void Start() override {}
		void Update() override {}

		Component* DuplicateComponent(uint32_t newID) override {
			TextComponent* newComp = new TextComponent(newID, m_textData, m_fontSize, m_fontStyle, m_fontName, m_textBoxRect.x, m_textBoxRect.y, m_textBoxRect.w, m_textBoxRect.h);
			return newComp;
		}
		
		void RenderText();
		void SetPosOnScreen(float x, float y, float xScale, float yScale);
		void SetAngle(float angle);

		// Setters
		void SetText(std::string text);
		void SetTextSize(uint32_t size);
		void SetFontStyle(uint32_t style);
		void SetFontName(std::string newName);

		// Getters
		std::string GetFontName() { return m_fontName; }
		std::string GetTextData() { return m_textData; }
		uint32_t GetFontStyle() { return m_fontStyle; }
		uint32_t& GetTextSize() { return m_fontSize; }

		int m_width, m_height, m_xPos, m_yPos;
		uint32_t m_fontStyle = 0;

		std::string filePath = "";
		SDL_Surface* surfaceMessage = nullptr;
	private:
		float m_angle;
		std::string m_textData;
		uint32_t m_fontSize;
		SDL_Rect m_textBoxRect;

		const char* m_fontName;
		SDL_Color m_textColour;
		TTF_Font* m_textFont = nullptr;
		SDL_Texture* m_textTexture;
	};
}