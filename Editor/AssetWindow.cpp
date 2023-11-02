#include "AssetWindow.h"
#include "Editor.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include <vector>

using namespace Editor;

std::vector<asset_folders> folders;
char newFolderNameBuffer[256] = "";

assetwindow::assetwindow()
{
    folders.emplace_back("Images");
    folders.emplace_back("Audios");
    folders.emplace_back("Scripts");


    unsigned int fSize = folders.size();

    if (ImGui::Begin("Asset Window"))
    {
        ImGui::Separator();

        if (ImGui::BeginPopupContextWindow()) // Right click options 
        {

            //if (ImGui::MenuItem("Add Folder"))
            //{
            //    ImGui::OpenPopup("Add Folder Popup");
            //}

            if (ImGui::MenuItem("Import..."))
            {
                std::cout << "Import" << std::endl;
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


/*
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
*/


        //Buttons
        /*if (ImGui::Button("New Folder"))
        {
            ImGui::OpenPopup("Add Folder Popup");
        }

        if (ImGui::Button("Remove last item") && !folders.empty())
            folders.pop_back();
            */
    }

    ImGui::End();
}

assetwindow::~assetwindow()
{

}




// 1 - Being able to right click on the asset window and have different options (DONE)
// 2 - Being able to name the folders when clicking on "Add Folder". 
// 3 - Being able to drag and move files & folders around in the asset window.


//Get rid of add folder function.
//When running the code, the asset window should render with folders.
//(Images folder, audio folder & scripts folder) (PNG, WAV, 