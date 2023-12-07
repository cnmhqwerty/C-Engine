#include "Effect.h"
#include "EditorUtil.h"
#include "imgui.h"
#include <Windows.h>



namespace Editor
{
    void Effect::SetSelectedItem(EditorUtil& values, const std::wstring& selectedItem)
    {
        values.selectedEffectFile = selectedItem;
    }

    Effect::Effect(EditorUtil& values)
    {
        std::wstring effectDestinationFolder = values.destinationFolder;
        effectDestinationFolder += L"Audio"; //Folder location/destination
        std::vector<std::wstring> contextMenuItems = values.ListFilesInFolderAsVector(effectDestinationFolder); //Implemented in EditorUtil  

        if (ImGui::Begin("Effect Source"))
        {
            static char searchBuffer[256] = "";
            ImGui::InputText("Sound File", searchBuffer, sizeof(searchBuffer));

            // Check if mouse is on the search box. Then check if the right button is clicked. If it has, open the context menu.
            if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(1))
                ImGui::OpenPopup("SearchBarContextMenu");

            //ContextMenu
            if (ImGui::BeginPopup("SearchBarContextMenu"))
            {
                ImGui::BeginChild("ContextChild", ImVec2(200, contextMenuItems.size() * ImGui::GetTextLineHeightWithSpacing()), true);

                for (const auto& menuItem : contextMenuItems)
                {
                    std::string narrowMenuItem(menuItem.begin(), menuItem.end());

                    //Item selected 
                    if (ImGui::Selectable(narrowMenuItem.c_str()))
                    {
                        std::wcout << L"Selected file: " << menuItem << std::endl;
                        SetSelectedItem(values, menuItem);

                        // Set the selected item in the search buffer
                        strcpy_s(searchBuffer, sizeof(searchBuffer), narrowMenuItem.c_str());

                        // Import the selected audio file
                        ImGui::CloseCurrentPopup(); //Close the pop up automatically after selecting an item.
                    }
                }

                ImGui::EndChild();
                ImGui::EndPopup();
            }

            ImGui::Checkbox("Mute", &values.effectIsMuted);
            ImGui::Checkbox("Loop", &values.effectIsLooped);
            ImGui::SliderInt("% Volume", &values.effectVolume, 0, 100);
            ImGui::SeparatorText("Panning");
            ImGui::InputInt("Left", &values.effectPanningLeft);
            ImGui::InputInt("Right", &values.effectPanningRight);
            ImGui::SeparatorText("Position");
            ImGui::InputFloat("Angle", &values.effectPositionAngle);
            ImGui::InputFloat("Distance", &values.effectPositionDistance);
        }
        ImGui::End();
    }

    Effect::~Effect()
    {
    }
}