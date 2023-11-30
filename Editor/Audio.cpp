#include "Audio.h"
#include "EditorUtil.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include <filesystem>
#include <Windows.h>



namespace Editor
{
    void Audio::SetSelectedItem(EditorUtil& values, const std::wstring& selectedItem) 
    {
        values.selectedAudioFile = selectedItem;
    }

<<<<<<< Updated upstream
    void Audio::ImportAudioFile(const std::wstring& filePath)
    {
        //Need logic to import audio files 

    }

    Audio::Audio(EditorUtil& values, EditVariables& inputBox)
=======
    Audio::Audio(EditorUtil& values)
>>>>>>> Stashed changes
    {
        std::wstring audioDestinationFolder = values.destinationFolder;
        audioDestinationFolder += L"Audio"; //Folder location/destination
        std::vector<std::wstring> contextMenuItems = values.ListFilesInFolderAsVector(audioDestinationFolder); //Implemented in EditorUtil  

        if (ImGui::Begin("Audio Source"))
        {
<<<<<<< Updated upstream
            //Search buffer.  
            static char searchBuffer[256] = ""; 
            ImGui::InputText(" ", searchBuffer, sizeof(searchBuffer));  
=======
            static char searchBuffer[256] = "";
            ImGui::InputText("Sound File", searchBuffer, sizeof(searchBuffer));
>>>>>>> Stashed changes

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
<<<<<<< Updated upstream
                        ImportAudioFile(audioDestinationFolder + L"\\" + menuItem); //Logic is not there yet
=======
>>>>>>> Stashed changes

                        ImGui::CloseCurrentPopup(); //Close the pop up automatically after selecting an item.
                    }
                }

                ImGui::EndChild();
                ImGui::EndPopup();
            }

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





