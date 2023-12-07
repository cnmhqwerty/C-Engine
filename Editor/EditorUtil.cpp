#include "EditorUtil.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include <windows.h>
#include <Commdlg.h> 
#include <codecvt>

std::wstring Editor::EditorUtil::destinationFolder;
wchar_t Editor::EditorUtil::projectPath[MAX_PATH];

Editor::EditorUtil::EditorUtil()
{
    //audio
    isMuted=false;
    isLooped=false;
    playOnAwake=false;
    unstarted = true;
    strcpy_s(buttonDisplay, "Play");
    pitch=0;
    reverb=0;
    volume=0;
    soundPlayFromSeconds = 0.0;
    selectedAudioFile = L"";
    GetModuleFileName(NULL, projectPath, MAX_PATH);
    destinationFolder = getFilePath(L"\\Assets\\");


    //effect
    effectIsMuted = false;
    effectIsLooped = false;
    effectVolume = 0;
    effectPanningLeft = 0;
    effectPanningRight = 0;
    effectPositionAngle = 0.0f;
    effectPositionDistance = 0.0f;
    selectedEffectFile = L"";
    
    
}

///////////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////////

/*
   @brief Gets the extension of a file.
   @param The file path of the file we are looking at.
   @return A wstring containing the extension.
*/
std::wstring Editor::EditorUtil::getFileExtension(const std::wstring& filePath)
{
    //find the start of the extension
    size_t dotPosition = filePath.find_last_of(L'.');

    //if a dot is found in the string we are looking at we return the string coming after the dot
    if (dotPosition != std::wstring::npos) {
        return filePath.substr(dotPosition + 1);
    }

    return L"";
}


///////////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////////

/*
   @brief Finds the file path of a given folder.
   @param The name of the folder searching for.
   @return A wstring containing the folder path/destination.
*/
std::wstring Editor::EditorUtil::getFilePath(const std::wstring& folderName)
{
    //remove the runtime bit of the path
    std::wstring searchString = L"\\x64\\Editor Debug\\Main.exe";

    size_t position = std::wstring(projectPath).find(searchString);

    if (position != std::wstring::npos)
    {
        projectPath[position] = L'\0';
    }

    //alterate the destination folder so it doesnt contain the runtime bit
    std::wstring destinationFolder = projectPath;

    //adding the folder given at the end of the path
    if (destinationFolder.back() != L'\\')
    {
        destinationFolder += folderName;
    }

    return destinationFolder;
}

///////////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////////

/*
   @brief Lists all files in the specified folder.
   @param folderPath The path of the folder to list files from.
   @return A wstring containing the names of all files in the folder, separated by newline characters.
*/
std::wstring Editor::EditorUtil::ListFilesInFolder(const std::wstring& folderPath) {
    std::wstring files;
    std::vector<std::wstring> fileVector = ListFilesInFolderAsVector(folderPath);
    for (auto f : fileVector)
    {
        files += f;
        files += L"\n";
    }
    return files;
}

std::vector<std::wstring> Editor::EditorUtil::ListFilesInFolderAsVector(const std::wstring& folderPath) {

    std::vector<std::wstring> returnVal;
    WIN32_FIND_DATA foundFileData;
    HANDLE hFind = FindFirstFile((folderPath + L"\\*").c_str(), &foundFileData);

    std::wstring files;

    //checking for errors while opening the folder
    if (hFind != INVALID_HANDLE_VALUE) {
        while (true) {
            //check if in a file not a directory
            if (!(foundFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                returnVal.push_back(foundFileData.cFileName);
            }

            if (!FindNextFile(hFind, &foundFileData)) {
                // no more files
                break;
            }
        }

        FindClose(hFind);
    }
    else {
        files = L"Error while opening folder: " + folderPath;
        std::wcout << files << std::endl;
    }

    return returnVal;
}
///////////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////////

std::string Editor::EditorUtil::wstringTochar(const wchar_t* passable)
{
    constexpr int bufferSize = 32;
    char buffer[bufferSize];
    errno_t ret;
    size_t converted;
    ret = wcstombs_s(&converted, buffer, bufferSize, passable, bufferSize);
    if (ret == 32)
        buffer[31] = '\0';

    return buffer;
}


///////////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////////

//Searchbox function to search for audio files. 
//When an audio item is selected from the context menu, it updates the selectedAudioFile variable
namespace Editor {

    // Function to display context menu for audio items
    void EditorUtil::ShowAudioContextMenu() {

        if (ImGui::BeginPopup("SearchBarContextMenu"))
        {
            std::vector<std::wstring> audioItems = ListFilesInFolderAsVector(destinationFolder);

            ImGui::BeginChild("ContextChild", ImVec2(200, audioItems.size() * ImGui::GetTextLineHeightWithSpacing()), true);

            for (const auto& menuItem : audioItems) {
                std::string narrowMenuItem(menuItem.begin(), menuItem.end());

                // Item selected
                if (ImGui::Selectable(narrowMenuItem.c_str())) {
                    // Handle item selection here
                    selectedAudioFile = menuItem;

                    
                    ImGui::CloseCurrentPopup(); // Close the popup automatically after selecting an item.
                }
            }

            ImGui::EndChild();
            ImGui::EndPopup();
        }
    }

    void EditorUtil::SetSelectedItem(EditorUtil& values, const std::wstring& selectedItem)
    {
        values.selectedAudioFile = selectedItem;
    }
}



Editor::EditorUtil::~EditorUtil()
{
}
