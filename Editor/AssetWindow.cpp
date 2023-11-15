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

//std::vector<asset_folders> folders;
char newFolderNameBuffer[256] = "";


OPENFILENAME ofn;

WCHAR szFile[100];


std::vector<asset_folders> folders = { asset_folders("Images"), asset_folders("Audios"), asset_folders("Scripts") };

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

                // Use GetOpenFileNameW for importing files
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

                if (GetOpenFileNameW(&ofn))
                {
                    // Handle the selected file (import it or perform other actions)
                    std::wstring selectedFilePath(szFile);
                    std::wcout << L"Selected File: " << selectedFilePath << std::endl;
                }
                else
                {
                    // Cancel or error in GetOpenFileNameW
                    DWORD error = CommDlgExtendedError();
                    if (error != 0)
                    {
                        wprintf(L"GetOpenFileNameW Error %d\n", error);
                    }
                    else
                    {
                        wprintf(L"User canceled the Open File dialog.\n");
                    }
                }
            }

            ImGui::EndPopup();
        }



        // Tree node to display folder information
        for (unsigned int i = 0; i < fSize; i++)
        {
            if (ImGui::TreeNode((folders[i].name + "##" + std::to_string(i)).c_str()))
            {
                ImGui::Text("Folder Name: %s", folders[i].name.c_str());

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

        
    }

    ImGui::End();
}

wchar_t* convertCharArrayToLPCWSTR(const char* charArray)
{
    wchar_t* wString = new wchar_t[4096];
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



