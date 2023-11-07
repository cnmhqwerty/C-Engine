#include "Audio.h"
#include "AudioValues.h"

#include "AudioValues.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"


Editor::Audio::Audio(AudioValues& values, EditVariables& inputBox)
{
	if (ImGui::Begin("Audio Source")) 
	{
		//Search bar
		static char searchBuffer[256] = "";
		ImGui::InputText("Search", searchBuffer, sizeof(searchBuffer));

		ImGui::Checkbox("Mute",&values.isMuted);
		ImGui::Checkbox("Loop", &values.isLooped);
		ImGui::Checkbox("Play On Awake", &values.playOnAwake);
		inputBox.InputVar();//calling for prio
		ImGui::SliderInt("Pitch", &values.pitch, 0, 10);
		ImGui::SliderInt("Reverb", &values.reverb, 0, 10);
		ImGui::SliderInt("% Volume", &values.volume, 0, 100);
	}ImGui::End();
}

Editor::Audio::~Audio()
{
}