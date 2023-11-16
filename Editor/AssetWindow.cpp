#include "AssetWindow.h"
#include "Editor.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include <vector>
#include <windows.h>
#include <Commdlg.h> 



using namespace Editor;

std::vector<asset_folders> folders = { asset_folders("Images"), asset_folders("Audio"), asset_folders("Scripts") };
char newFolderNameBuffer[256] = "";

std::wstring getFilePath();
std::wstring getFileExtension(const std::wstring& filePath);

OPENFILENAME ofn;

WCHAR szFile[100] ;
wchar_t projectPath[MAX_PATH];


assetwindow::assetwindow()
{
    unsigned int fSize = folders.size();

    if (ImGui::Begin("Asset Window"))
    {
        ImGui::Separator();


        if (ImGui::BeginPopupContextWindow()) // Right click options 
        {


            if (ImGui::MenuItem("Import..."))
            {
                std::cout << "Import" << std::endl;
               
                ZeroMemory(&ofn, sizeof(ofn));
                ofn.lStructSize = sizeof(ofn);
                ofn.hwndOwner = NULL;
                ofn.lpstrFile = szFile;
                ofn.lpstrFile[0] = '\0';
                ofn.nMaxFile = sizeof(szFile);
                ofn.lpstrFilter = __TEXT("All\0*.*\0Text\0*.TXT\0");
                ofn.nFilterIndex = 1;
                ofn.lpstrFileTitle = NULL;
                ofn.nMaxFileTitle = 0;
                ofn.lpstrInitialDir = NULL;
                ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

                if (GetSaveFileNameW(&ofn))
                {

                    std::wstring selectedFilePath(szFile);

                    GetModuleFileName(NULL, projectPath, MAX_PATH);

                    std::wstring destinationFolder = getFilePath();

                    std::wstring fileExtension = getFileExtension(selectedFilePath);
                    bool isSupported = false;

                    if (fileExtension == L"png") {
                        destinationFolder += L"Images\\";
                        isSupported = true;
                    }
                    else if (fileExtension == L"wav") {
                        destinationFolder += L"Audio\\";
                        isSupported = true;
                    }
                    else if (fileExtension == L"lua") {
                        destinationFolder += L"Scripts\\";
                        isSupported = true;
                    }

                    wprintf(L"File saved to: %s\n", destinationFolder.c_str());

                    if (isSupported)
                    {
                        std::wstring destinationPath = destinationFolder + selectedFilePath.substr(selectedFilePath.find_last_of(L"\\") + 1);

                        if (CopyFile(selectedFilePath.c_str(), destinationPath.c_str(), FALSE))
                        {
                            wprintf(L"File saved to: %s\n", destinationPath.c_str());
                        }
                        else
                        {
                            DWORD error = GetLastError();
                            LPVOID errorMessage;
                            FormatMessage(
                                FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
                                NULL,
                                error,
                                0,
                                (LPWSTR)&errorMessage,
                                0,
                                NULL);
                        }
                    }
                    else
                    {
                        wprintf(L"Unsupported file type.\n");
                    }
                }
                else
                {
                    // cancel or error in GetSaveFileNameW
                    DWORD error = CommDlgExtendedError();
                    if (error != 0)
                    {
                        wprintf(L"GetSaveFileNameW Error %d\n", error);
                    }
                    else
                    {
                        wprintf(L"User canceled the Save As dialog.\n");
                    }
                }

                
            }

            ImGui::EndPopup();
        }
    }


    // Tree node to display folder information
    for (unsigned int i = 0; i < fSize; i++)
    {
        if (ImGui::TreeNode((folders[i].name + "##" + std::to_string(i)).c_str()))
        {
            ///go to project path
            std::wstring findDestinationFolder = getFilePath();
            ///search if there is anything in
            ImGui::Text("Folder Name: %s", findDestinationFolder + folders[i].name.c_str());

            // Right-click on a folder to show options
            if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(1))
                ImGui::OpenPopup("FolderContextMenu");

            // Context menu for folders
            if (ImGui::BeginPopup("FolderContextMenu"))
            {
                // Add sub-folder option
                if (ImGui::MenuItem("Add Sub-Folder"))
                {
                        
                        
                    std::string newSubFolderName = "New Sub-Folder"; // Replace with user input
                    folders[i].subFolders.push_back(asset_folders(newSubFolderName));
                }

                ImGui::EndPopup();
            }

            // Recursively display sub-folders
            DisplaySubFolders(folders[i]);

            ImGui::TreePop();
        }
    }


    static char searchBuffer[256] = "";
    ImGui::InputText("-", searchBuffer, sizeof(searchBuffer));

    // Interactable box
    if (ImGui::Button("Search"))
    {
        std::cout << "Button clicked! Searching for: " << searchBuffer << std::endl;
    }

    ImGui::End();
}


std::wstring getFileExtension(const std::wstring& filePath) 
{
    size_t dotPosition = filePath.find_last_of(L'.');
    if (dotPosition != std::wstring::npos) {
        return filePath.substr(dotPosition + 1);
    }
    return L"";
}

std::wstring getFilePath() 
{
    std::wstring searchString = L"\\x64\\Editor Debug\\Main.exe";

    size_t position = std::wstring(projectPath).find(searchString);

    if (position != std::wstring::npos)
    {
        projectPath[position] = L'\0';
    }

    std::wstring destinationFolder = projectPath;

    wprintf(L"Project Path: %s\n", destinationFolder.c_str());

    if (destinationFolder.back() != L'\\')
    {
        destinationFolder += L"\\Assets\\";
    }

    return destinationFolder;
}

wchar_t *convertCharArrayToLPCWSTR(const char* charArray)
{
    wchar_t* wString=new wchar_t[4096];
    MultiByteToWideChar(CP_ACP, 0, charArray, -1, wString, 4096);
    return wString;
}




void assetwindow::DisplaySubFolders(asset_folders& folder)
{
    for (unsigned int i = 0; i < folder.subFolders.size(); i++)
    {
        if (ImGui::TreeNode((folder.subFolders[i].name + "##" + std::to_string(i)).c_str()))
        {
            ImGui::Text("Folder Name: %s", folder.subFolders[i].name.c_str());

            // Right-click on a sub-folder to show options
            if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(1))
                ImGui::OpenPopup("SubFolderContextMenu");

            
            if (ImGui::BeginPopup("SubFolderContextMenu"))
            {
                // Add sub-folder option
                if (ImGui::MenuItem("Add Sub-Folder"))
                {
                    
                    
                    std::string newSubFolderName = "New Sub-Folder"; // Replace with user input
                    folder.subFolders[i].subFolders.push_back(asset_folders(newSubFolderName));
                }

                ImGui::EndPopup();
            }

            
            DisplaySubFolders(folder.subFolders[i]);

            ImGui::TreePop();
        }
    }
}



assetwindow::~assetwindow()
{

}





// 1 - Being able to right click on the asset window and have different options (DONE)
// 2 - Being able to name the folders when clicking on "Add Folder". 
// 3 - Get rid of the add folder buttons and right click add folder.

// Have pre-made folders when running the code (E.G. Image folders, audio folders...)
// PNG, WAV, LUA (IMAGES, AUDIOS, SCRIPTS)...
// 3 - Being able to drag and move files & folders around in the asset window.

