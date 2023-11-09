#include "Audio.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>

namespace Editor
{
	Editor::Audio::Audio()
	{
		if (ImGui::Begin("Audio Source"))
		{
			static char searchBuffer[256] = "";
			ImGui::InputText("-", searchBuffer, sizeof(searchBuffer));
			ImGui::SameLine();

			if (ImGui::Button("Search"))
			{
				std::cout << "Searching..." << std::endl;
			}

			if (ImGui::BeginPopupContextItem("SearchBarContextMenu"))
			{
				if (ImGui::BeginMenu("WAV/AUDIO"))
				{
					if (ImGui::MenuItem("Option 1"))
					{

					}

					if (ImGui::MenuItem("Option 2"))
					{

					}

					if (ImGui::MenuItem("Option 3"))
					{

					}

					ImGui::EndMenu();
				}

				ImGui::EndPopup();
			}



			// Check if mouse is on the search box. Then check if right button is clicked. If it has, open context menu.  
			if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(1))
				ImGui::OpenPopup("SearchBarContextMenu");

			ImGui::Checkbox("Mute", &isMuted);
			ImGui::Checkbox("Loop", &isLooped);
			ImGui::Checkbox("Play On Awake", &playOnAwake);
			//ImGui::InputInt("Priority", &priority);
			ImGui::SliderInt("Pitch", &pitch, 0, 10);
			ImGui::SliderInt("Reverb", &reverb, 0, 10);
		}ImGui::End();

	}
}


Editor::Audio::~Audio()
{

}


//So far if I add the search button next to the search box, the right click function stops working for some reason.  