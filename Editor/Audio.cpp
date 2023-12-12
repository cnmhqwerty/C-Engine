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
        values.SetSelectedItem(values, selectedItem);
    }

    Audio::Audio(EditorUtil& values)
    {
        std::wstring audioDestinationFolder = values.destinationFolder;
        audioDestinationFolder += L"Audio"; // Folder location/destination
        std::vector<std::wstring> contextMenuItems = values.ListFilesInFolderAsVector(audioDestinationFolder); // Implemented in EditorUtil  

        if (ImGui::Begin("Audio Source"))
        {
            static char searchBuffer[256] = "";
            ImGui::InputText("Sound File", searchBuffer, sizeof(searchBuffer));
            

            // Check if mouse is on the search box. Then check if the right button is clicked. If it has, open the context menu.
            if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(1))
                ImGui::OpenPopup("SearchBarContextMenu");

            // ContextMenu
            if (ImGui::BeginPopup("SearchBarContextMenu"))
            {
                ImGui::BeginChild("ContextChild", ImVec2(200, contextMenuItems.size() * ImGui::GetTextLineHeightWithSpacing()), true);

                for (const auto& menuItem : contextMenuItems)
                {
                    // Check if the file has the desired extension (in this case .mp3 and .wav)
                    if (menuItem.size() >= 4 &&
                        (menuItem.substr(menuItem.size() - 4) == L".mp3" || menuItem.substr(menuItem.size() - 4) == L".wav"))
                    {
                        std::string narrowMenuItem(menuItem.begin(), menuItem.end());

                        // Item selected 
                        if (ImGui::Selectable(narrowMenuItem.c_str()))
                        {
                            // Handle item selection
                            std::wcout << L"Selected file: " << menuItem << std::endl;
                            SetSelectedItem(values, menuItem);

                            strcpy_s(searchBuffer, sizeof(searchBuffer), narrowMenuItem.c_str()); // Set the selected item in the search buffer

                            ImGui::CloseCurrentPopup(); // Close the popup automatically after selecting an item.
                        }
                    }
                }
                ImGui::EndChild();
                ImGui::EndPopup();
            }

            Mix_Music* Music;
            std::string test = values.wstringTochar(values.selectedAudioFile.c_str());
            Music = Mix_LoadMUS(test.c_str());

            // ::Audio::MusicComponent comp(SoundManager::Instance(), test.c_str(), &values.playOnAwake, Music);

            ImGui::Checkbox("Mute", &values.isMuted);
            ImGui::Checkbox("Play On Awake", &values.playOnAwake);
            ImGui::SliderInt("% Volume", &values.volume, 0, 100);
            ImGui::InputDouble("Play from Seconds", &values.soundPlayFromSeconds);
        }
        ImGui::End();
    }

    Audio::~Audio()
    {
    }
}