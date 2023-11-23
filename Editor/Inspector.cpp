#include "Inspector.h"
#include "Hierarchy.h"
#include "Editor.h"
#include "../Runtime/GameObject.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

using namespace Editor;
Runtime::GameObject* object;

void Inspector::RunInspector() {

    object = Hierarchy::node_clicked;

    if (ImGui::Begin("Inspector Window"))
    {
        ImGui::SeparatorText("ObjectName");
        if (object != NULL)
        {
            Runtime::TransformComponent* t = dynamic_cast<Runtime::TransformComponent*>(object->GetComponents()[0]);
        }
        else {
            std::cout << "object null" << std::endl;
        }

        ImGui::End();
    }
}