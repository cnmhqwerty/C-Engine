#pragma once
#include "imgui.h"

namespace Editor{
	class EditColors {

	public:
		void DisplayEditColors();
		ImVec4 barColor;
		ImVec4 windowBgColor;

		float red = 64.0f;
		float green = 27;
		float blue = 255.0f;
		float alpha = 179.0f;

	private:
		void CreateColorPicker();
	};
}