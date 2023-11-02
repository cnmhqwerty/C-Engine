#include "Audio.h"
#include "AudioValues.h"

#include "AudioValues.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include <string.h>
#include <Windows.h>

using namespace std;

Editor::Audio::Audio(AudioValues& values, EditVariables& inputBox)
{
	if (ImGui::Begin("Audio Source")) 
	{
		ImGui::Checkbox("Mute",&values.isMuted);
		ImGui::Checkbox("Loop", &values.isLooped);
		ImGui::Checkbox("Play On Awake", &values.playOnAwake);
		inputBox.InputVar();
		ImGui::SliderInt("Pitch", &values.pitch, 0, 10);
		ImGui::SliderInt("Reverb", &values.reverb, 0, 10);
		ImGui::SliderInt("% Volume", &values.volume, 0, 100);
		if (ImGui::Button(values.buttonDisplay))
		{
			string s;
			if (values.unstarted) 
			{
				s = "Pause";
				values.unstarted=false;
			}
			else 
			{
				s = "Play";
				values.unstarted=true;
			}
			strcpy_s(values.buttonDisplay, (const char*)s.c_str());
			cout << values.unstarted;
		}
	}ImGui::End();
}

Editor::Audio::~Audio()
{
}