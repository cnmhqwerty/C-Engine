/*

#include "Editor.h"
#include "AssetWindow.h"
#include <vector>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

using namespace Editor;

/// <summary>
/// ///////////////// WORKING ON THIS
/// </summary>

class AssetWindow {
public:
    AssetWindow(std::vector<Asset>& assets) : assets(assets) {

        assets.emplace_back("Asset1");
        assets.emplace_back("Asset2");
    }

    void Render() {
        if (ImGui::Begin("Asset Window"))
        {
            ImGui::SeparatorText("Assets");

            for (const auto& asset : assets)
            {
                if (ImGui::TreeNodeEx(asset.name.c_str(), ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen))
                {
                    ImGui::TreePop();
                }
            }

            ImGui::SeparatorText("Tools");

            if (ImGui::Button("Add Folder"))
                assets.emplace_back("New Folder");

            if (ImGui::Button("Remove Folder") && !assets.empty())
                assets.pop_back();
        }
        ImGui::End();
    }

private:
    std::vector<Asset>& assets;
};

*/