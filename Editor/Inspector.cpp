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
        if (object != NULL) {
            ImGui::SeparatorText(object->name.c_str());
            for (Runtime::Component* comp : object->GetComponents()) {
                if (dynamic_cast<Runtime::TransformComponent*>(comp)) {
                    // Is Transform component
                    Runtime::TransformComponent* transformComp = dynamic_cast<Runtime::TransformComponent*>(comp);
                    ImGui::SeparatorText("Transform Position");
                    ImGui::InputFloat("X:", &transformComp->m_xPos);
                    //ImGui::InputFloat(("Y:", to_string(transformComp->yPos).c_str()));
                }
                else {
                    // Error - Component type wasn't found

                }
            }
        }
        ImGui::End();
    }
}