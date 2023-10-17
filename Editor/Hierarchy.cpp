#include "Hierarchy.h"

#include <iostream>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "Editor.h"

using namespace Editor;

static int clicked = 0;

Hierarchy::Hierarchy()
{
    if (ImGui::Begin("Hierarchy"))
    {
        ImGui::SeparatorText("Tools");
        if (ImGui::Button("Add Object"))
            clicked++;
            //std::cout << clicked;
        if (ImGui::Button("Remove Object"))
            clicked--;
            //std::cout << clicked;
        ImGui::SeparatorText("Objects Below");
        //for (int i = 0; i == clicked; i++)
        //{
            if (ImGui::TreeNode("Object"))
            {
                ImGui::Text("Child1");
                ImGui::TreePop();
            }
        //}
    }
        ImGui::End();
}

Hierarchy::~Hierarchy()
{
}