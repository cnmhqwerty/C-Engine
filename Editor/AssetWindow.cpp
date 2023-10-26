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






















/*
using namespace Editor;
AssetWindow::AssetWindow() {}

AssetWindow::AssetWindow(std::vector<std::string>& assets) : assets(assets){
    
    assets.emplace_back("Asset1");
    assets.emplace_back("Asset2");
}

void AssetWindow::Render() {
    std::cout << "Rendering Asset Window\n";
    if (ImGui::Begin("Asset Window"))
    {
        ImGui::SeparatorText("Assets");

        for (const auto& asset : assets)
        {
            if (ImGui::TreeNodeEx(asset.c_str(), ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen))
            {
                // Display additional information or child nodes here
                ImGui::TreePop();
            }
        }

        ImGui::SeparatorText("Tools");

        if (ImGui::Button("Add Asset"))
            assets.emplace_back("New Asset");

        if (ImGui::Button("Remove Asset") && !assets.empty())
            assets.pop_back();
    }
    ImGui::End();
}
*/