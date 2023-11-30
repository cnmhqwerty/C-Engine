#include "Audio.h"
#include "EditorUtil.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include <filesystem>
#include <Windows.h>
#include "MusicComponent.h"
#include "SoundManager.h"



namespace Editor
{
    void Audio::SetSelectedItem(EditorUtil& values, const std::wstring& selectedItem) 
    {
        values.selectedAudioFile = selectedItem;
    }

    Audio::Audio(EditorUtil& values)
    {
        std::wstring audioDestinationFolder = values.destinationFolder;
        audioDestinationFolder += L"Audio"; //Folder location/destination
        std::vector<std::wstring> contextMenuItems = values.ListFilesInFolderAsVector(audioDestinationFolder); //Implemented in EditorUtil  

        if (ImGui::Begin("Audio Source"))
        {
            static char searchBuffer[256] = "";
            ImGui::InputText("Sound File", searchBuffer, sizeof(searchBuffer));

            // Check if mouse is on the search box. Then check if the right button is clicked. If it has, open the context menu.
            if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(1))
                ImGui::OpenPopup("SearchBarContextMenu");

            //ImGui::SameLine();
            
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

            Mix_Music* Music;
            string test= values.wstringTochar(values.selectedAudioFile.c_str());
            Music = Mix_LoadMUS(test.c_str());

            //::Audio::MusicComponent comp(SoundManager::Instance(), test.c_str(), &values.playOnAwake, Music);

            // Display the selected item next to the search bar 
            //ImGui::Text("Selected Item: %ls", values.selectedAudioFile.c_str());



            ImGui::Checkbox("Mute", &values.isMuted);
            ImGui::Checkbox("Play On Awake", &values.playOnAwake);
            ImGui::SliderInt("% Volume", &values.volume, 0, 100);
        }
        ImGui::End();
    }

    Audio::~Audio()
    {
    }
}





