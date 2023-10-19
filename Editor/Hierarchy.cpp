#include "Hierarchy.h"

#include <iostream>
#include <vector>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "Editor.h"

using namespace Editor;

std::vector<hierarchy_objects> objects;

hierarchy::hierarchy()
{
    if (ImGui::Begin("Hierarchy"))
    {
        unsigned int obSize = objects.size();
        ImGui::SeparatorText("Tools");
        if (ImGui::Button("Add Object"))
            objects.emplace_back("object");
            //clicked++;
            //std::cout << clicked;
        if (ImGui::Button("Remove Object"))
            objects.pop_back();
            //clicked--;
            //std::cout << clicked;
        ImGui::SeparatorText("Objects Below");
        for (unsigned int i = 0; i < obSize; i++)
        {
            if (ImGui::TreeNode(objects[i].name))
            {
                ImGui::TreePop();
            }
        }
    }
        ImGui::End();
}

hierarchy::~hierarchy()
{
}