#include "AssetWindow.h"
#include "Editor.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <stdio.h>
#include <iostream>
#include <vector>

using namespace Editor;

std::vector<asset_folders> folders;

assetwindow::assetwindow()
{
    unsigned int fSize = folders.size();

    if (ImGui::Begin("Asset Window"))
    {
        ImGui::SeparatorText("Folders");
        for (unsigned int i = 0; i < fSize; i++)
        {
            if (ImGui::TreeNode((folders[i].name + std::to_string(i)).c_str()))
            {
                ImGui::TreePop();
            }
        }
        //ImGui::SeparatorText("Tools");
        if (ImGui::Button("Add Folder"))
            folders.emplace_back("folder");
        if (ImGui::Button("Add File"))
            folders.emplace_back("file");

        if (ImGui::Button("Remove last item"))
            folders.pop_back();




    }
    ImGui::End();
}

assetwindow::~assetwindow()
{

}




// 1 - Being able to right click on the asset window and have different options
// 2 - Being able to drag and move files & folders around in the asset window