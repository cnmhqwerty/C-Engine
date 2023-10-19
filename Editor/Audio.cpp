#include "Audio.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

Editor::Audio::Audio()
{
	if (ImGui::Begin("Audio")) 
	{
		ImGui::Checkbox("Mute",&isMuted);
	}ImGui::End();
}

Editor::Audio::~Audio()
{
}
