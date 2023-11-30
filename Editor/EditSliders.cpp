#include "EditSliders.h"

using namespace Editor;

void EditSliders::SlideSlider()
{
	ImGui::SliderInt(label.c_str(), &input, min, max);

	if (ImGui::IsMouseDown(0)&&ImGui::IsWindowFocused())
	{
		store = false;
	}
	else if (!store) 
	{
		redoStack->Empty();
		undoStack->Add(new SliderCommand(&storedInput, &input, min));
		storedInput = input;
		store = true;
	}
}

int EditSliders::ReturnVal() { return storedInput; }