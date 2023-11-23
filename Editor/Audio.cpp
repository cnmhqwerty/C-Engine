#include "Audio.h"
#include "AudioValues.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include <filesystem>
#include <Windows.h>



namespace Editor
{

    void Audio::ListFilesInFolder(const std::wstring& folderPath)
    {
        std::wstring desktopPath = L"C:\\Users\\dawoo\\Desktop\\GamesEngines2324\\Assets\\Audio";
        std::wstring audioFolderPath = desktopPath + L"C:\\Users\\dawoo\\Desktop\\GamesEngines2324\\Assets\\Audio";

        // Get the absolute path to the provided folder path
        //std::filesystem::path absolutePath = std::filesystem::absolute(audioFolderPath);


        WIN32_FIND_DATA foundFileData;
        HANDLE hFind = FindFirstFile((folderPath + L"\\*").c_str(), &foundFileData);

        if (hFind != INVALID_HANDLE_VALUE)
        {
            while (true)
            {
                if (!(foundFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
                {
                    contextMenuItems.push_back(foundFileData.cFileName);
                }

                if (!FindNextFile(hFind, &foundFileData))
                {
                    break;
                }
            }

            FindClose(hFind);
        }
        else
        {
            std::wcerr << L"Error opening folder: " << folderPath << std::endl;
        }
    }

    void Audio::SetSelectedItem(AudioValues& values, const std::wstring& selectedItem)
    {
        values.selectedAudioFile = selectedItem;
    }

    void Audio::ImportAudioFile(const std::wstring& filePath)
    {
        std::wcout << L"Importing audio file: " << filePath << std::endl;
    }









    Audio::Audio(AudioValues& values, EditVariables& inputBox)
    {
        if (ImGui::Begin("Audio Source"))
        {
            static char searchBuffer[256] = "";
            ImGui::InputText("-", searchBuffer, sizeof(searchBuffer));

            // Check if mouse is on the search box. Then check if the right button is clicked. If it has, open the context menu.
            if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(1))
                ImGui::OpenPopup("SearchBarContextMenu");

            ImGui::SameLine();

            if (ImGui::BeginPopup("SearchBarContextMenu"))
            {
                // Get the directory path
                std::wstring audioFolderPath = L"C:\\Users\\dawoo\\Desktop\\GamesEngines2324\\Assets\\Audio";

                // Clear existing menu items
                contextMenuItems.clear();

                // List the files in the folder
                ListFilesInFolder(audioFolderPath);

                ImGui::BeginChild("ContextChild", ImVec2(200, contextMenuItems.size() * ImGui::GetTextLineHeightWithSpacing()), true);

                for (const auto& menuItem : contextMenuItems)
                {
                    std::string narrowMenuItem(menuItem.begin(), menuItem.end());

                    if (ImGui::Selectable(narrowMenuItem.c_str()))
                    {
                        std::wcout << L"Selected file: " << menuItem << std::endl;
                        SetSelectedItem(values, menuItem);

                        // Import the selected audio file
                        ImportAudioFile(audioFolderPath + L"\\" + menuItem);

                        ImGui::CloseCurrentPopup();
                    }
                }

                ImGui::EndChild();
                ImGui::EndPopup();
            }

            // Display the selected item in your audio window
            ImGui::Text("Selected Item: %ls", values.selectedAudioFile.c_str());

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





