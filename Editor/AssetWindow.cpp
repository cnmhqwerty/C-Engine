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

std::vector<asset_folders> folders;
char newFolderNameBuffer[256] = "";


OPENFILENAME ofn;

WCHAR szFile[100];




assetwindow::assetwindow()
{
    unsigned int fSize = folders.size();

    if (ImGui::Begin("Asset Window"))
    {
        ImGui::Separator();

        if (ImGui::BeginPopupContextWindow()) // Right click options 
        {
            if (ImGui::MenuItem("Add Folder"))
            {
                ImGui::OpenPopup("Add Folder Popup");
            }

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

                    std::wstring destinationFolder = L"D:\\GameEngine\\GamesEngines2324\\Assets\\";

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



        //Tree node to display folder information
        for (unsigned int i = 0; i < fSize; i++)
        {
            if (ImGui::TreeNode((folders[i].name + "##" + std::to_string(i)).c_str()))
            {
                ImGui::Text("Folder Name: %s", folders[i].name.c_str());
                ImGui::TreePop();
            }
        }



        // Popup for adding a new folder
        if (ImGui::BeginPopup("Add Folder Popup"))
        {
            ImGui::Text("Enter folder name:");
            ImGui::InputText("##newname", newFolderNameBuffer, IM_ARRAYSIZE(newFolderNameBuffer),
                ImGuiInputTextFlags_EnterReturnsTrue |
                ImGuiInputTextFlags_AutoSelectAll);

            if (ImGui::Button("Add"))
            {
                folders.emplace_back(newFolderNameBuffer);
                ImGui::CloseCurrentPopup();
                // Clear the buffer for the next use
                memset(newFolderNameBuffer, 0, sizeof(newFolderNameBuffer));
            }

            ImGui::EndPopup();
        }



        //Buttons
        if (ImGui::Button("New Folder"))
        {
            ImGui::OpenPopup("Add Folder Popup");
        }

        if (ImGui::Button("Remove last item") && !folders.empty())
            folders.pop_back();
    }

    ImGui::End();
}

wchar_t* convertCharArrayToLPCWSTR(const char* charArray)
{
    wchar_t* wString = new wchar_t[4096];
    MultiByteToWideChar(CP_ACP, 0, charArray, -1, wString, 4096);
    return wString;
}
assetwindow::~assetwindow()
{

}











/*
std::vector<asset_folders> folders = { asset_folders("Images"), asset_folders("Audios"), asset_folders("Scripts") };


assetwindow::assetwindow()
{
    unsigned int fSize = folders.size();

    if (ImGui::Begin("Asset Window"))
    {
        // Tree node to display folder information
        for (unsigned int i = 0; i < fSize; i++)
        {
            if (ImGui::TreeNode((folders[i].name + "##" + std::to_string(i)).c_str()))
            {
                ImGui::Text("Folder Name: %s", folders[i].name.c_str());
                ImGui::TreePop();
            }
        }

        // Interactable box
        if (ImGui::Button("Search"))
        {
            std::cout << "Button clicked!" << std::endl;
        }

        ImGui::End();
    }
}*/