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
// 3 - Get rid of the add folder buttons and right click add folder.

// Have pre-made folders when running the code (E.G. Image folders, audio folders...)
// PNG, WAV, LUA (IMAGES, AUDIOS, SCRIPTS)...
// 3 - Being able to drag and move files & folders around in the asset window.
