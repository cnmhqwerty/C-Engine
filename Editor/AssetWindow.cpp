#include "AssetWindow.h"
#include "imgui.h"
#include <iostream>
#include <vector>

namespace Editor
{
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
    }

    assetwindow::~assetwindow()
    {

    }
}




// 1 - Being able to right click on the asset window and have different options (DONE)
// 2 - Being able to name the folders when clicking on "Add Folder". 
// 3 - Being able to drag and move files & folders around in the asset window.


//Get rid of add folder function.
//When running the code, the asset window should render with folders.
//(Images folder, audio folder & scripts folder) (PNG, WAV, 




/*

        //Buttons
        /*if (ImGui::Button("New Folder"))
        {
            ImGui::OpenPopup("Add Folder Popup");
        }

        if (ImGui::Button("Remove last item") && !folders.empty())
            folders.pop_back();
            */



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

            //if (ImGui::MenuItem("Add Folder"))
            //{
            //    ImGui::OpenPopup("Add Folder Popup");
            //}