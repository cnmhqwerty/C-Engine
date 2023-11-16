#pragma once

namespace Editor{
	class EditColours {

	public:
		void DisplayEditColours();
		//static ImVec4 color;
		float red = 64.0f;
		float green = 27;
		float blue = 255.0f;
		float alpha = 179.0f;

	private:
		void CreateColourPicker();
	};
}