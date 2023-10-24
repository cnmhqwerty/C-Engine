///////// WORKING ON THIS ////////
#include "AssetWindow.h"
#include "Editor.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <stdio.h>
#include <iostream>

using namespace Editor;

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
