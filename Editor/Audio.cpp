#include "Audio.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

Editor::Audio::Audio()
{

		if (ImGui::Begin("Audio Source"))
		{
			ImGui::Checkbox("Mute", &isMuted);
			ImGui::Checkbox("Loop", &isLooped);
			ImGui::Checkbox("Play On Awake", &playOnAwake);
			//ImGui::InputInt("Priority", &priority);
			ImGui::SliderInt("Pitch", &pitch, 0, 10);
			ImGui::SliderInt("Reverb", &reverb, 0, 10);
		}ImGui::End();
	
}

Editor::Audio::~Audio()
{

}


/*void SliderPercent(float value, float* volume)
{
	float f = value * 100;
	if (ImGui::SliderFloat("Volume", volume, 0, 10)) 
	{
		value = *volume / 100.0f;
	}
}*/