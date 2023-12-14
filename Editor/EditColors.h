#pragma once
#include "imgui.h"

namespace Editor{
	class EditColors {

	public:
		void DisplayEditColors();
		void SyncColors(int optionID);
		void ResetDefaultColors(int optionID);
		void UpdateAutomaticColors();
		void PushInitialColors();
		ImVec4 barColor;
		ImVec4 windowBgColor;
		ImVec4 textColor;
		ImVec4 buttonHoverColor;
		ImVec4 buttonHoverColor2;
		ImVec4 buttonActiveColor;
		ImVec4 barColorBackground;

		float red = 64.0f;
		float green = 27;
		float blue = 255.0f;
		float alpha = 179.0f;

	private:
		void WriteToColors(int optionID, ImVec4 updatedColor);
	};
}