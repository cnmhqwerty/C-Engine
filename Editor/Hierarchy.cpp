#include "Hierarchy.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "Editor.h"

using namespace Editor;

Hierarchy::Hierarchy()
{
    if (ImGui::Begin("Hierarchy"))
    {
        if (ImGui::TreeNode("Object1"))
        {
            ImGui::SeparatorText("Child1");
        }
        ImGui::End();
    }
}

Hierarchy::~Hierarchy()
{
}