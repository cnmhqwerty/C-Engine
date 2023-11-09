#include "Audio.h"
#include "AudioValues.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

namespace Editor
{
    Audio::Audio(AudioValues& values, EditVariables& inputBox)
    {
        if (ImGui::Begin("Audio Source"))
        {
            // Search bar
            static char searchBuffer[256] = "";

            // Right-click menu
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

            // Text next to the search box
            ImGui::InputText("Search", searchBuffer, sizeof(searchBuffer));

            // Check if mouse is on the search box. Then check if right button is clicked. If it has, open context menu.  
            if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(1))
                ImGui::OpenPopup("SearchBarContextMenu");

            ImGui::Checkbox("Mute", &values.isMuted);
            ImGui::Checkbox("Loop", &values.isLooped);
            ImGui::Checkbox("Play On Awake", &values.playOnAwake);
            inputBox.InputVar(); // calling for prio
            ImGui::SliderInt("Pitch", &values.pitch, 0, 10);
            ImGui::SliderInt("Reverb", &values.reverb, 0, 10);
            ImGui::SliderInt("% Volume", &values.volume, 0, 100);
        }
        ImGui::End();
    }

    Audio::~Audio()
    {
    }
}