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

        if (ImGui::BeginPopupContextWindow())
        {
            if (ImGui::MenuItem("Add Folder"))
                folders.emplace_back("folder");

            if (ImGui::MenuItem("Import..."))
            {
                std::cout << "Import" << std::endl; // This bit needs modifying -> When clicking Import, a window needs to open from the pc so the user can import stuff.
            }

            ImGui::EndPopup();
        }

        for (unsigned int i = 0; i < fSize; i++)
        {
            if (ImGui::TreeNode((folders[i].name + std::to_string(i)).c_str()))
            {
                ImGui::TreePop();
            }
        }

        // Buttons that appear in the window to add folders, files and then remove them.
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