#include "Editor.h"
#include "Hierarchy.h"
#include <vector>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

using namespace Editor;
#if 0 // this needs fixing - class doesn't exist (also use capital first letter for a class)

std::vector<hierarchy_objects> objects;

hierarchy::hierarchy()
{
    if (ImGui::Begin("Hierarchy"))
    {
        unsigned int obSize = objects.size();
        
        ImGui::SeparatorText("Objects");
        for (unsigned int i = 0; i < obSize; i++)
        {
            if (ImGui::TreeNode((objects[i].name + std::to_string(i)).c_str()))
            {
                ImGui::TreePop();
            }
        }
        ImGui::SeparatorText("Tools");
        if (ImGui::Button("Add Object"))
            objects.emplace_back("object");

        if (ImGui::Button("Remove Object"))
            objects.pop_back();
        
    }
        ImGui::End();
}

hierarchy::~hierarchy()
{
}

#endif