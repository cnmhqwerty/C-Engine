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

                    ImGui::InputFloat("X:", &transformComp->xPos);
                    if ((ImGui::IsItemDeactivatedAfterEdit()&& tXStore != transformComp->xPos) || tXStore != transformComp->xPos && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
                    {
                        undoStack->Add(new InputFloat(&tXStore, &(transformComp->xPos)));
                        tXStore = transformComp->xPos;
                        tXStore = 0;
                    }

                    ImGui::InputFloat("Y:", &transformComp->yPos);
                    if ((ImGui::IsItemDeactivatedAfterEdit() && tYStore != transformComp->yPos) || tYStore != transformComp->yPos && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))
                    {
                        undoStack->Add(new InputFloat(&tYStore, &(transformComp->yPos)));
                        tYStore = transformComp->yPos;
                        tYStore = 0;
                    }
                }
                if (dynamic_cast<Graphics::SpriteRenderComponent*>(comp)) {
                    // Is Sprite Render component
                    Graphics::SpriteRenderComponent* SpriteComp = dynamic_cast<Graphics::SpriteRenderComponent*>(comp);
                    ImGui::Selectable("Sprite Renderer");
                    if (ImGui::BeginPopupContextItem()) // <-- use last item id as popup id
                    {
                        if (ImGui::Button("Remove Component"))
                            object->RemoveComponent(SpriteComp);
                        ImGui::EndPopup();
                    }
                    ImGui::SetItemTooltip("Right-click to open popup menu");//right click opens popup
                    ImGui::InputFloat("Width:", &SpriteComp->w);
                    ImGui::InputFloat("Height:", &SpriteComp->h);
                }
            }
            if (ImGui::Button("Add Component"))
            {
                ImGui::OpenPopup("Add New Component");
            }

            if (ImGui::BeginPopupContextItem("Add New Component"))
            {
                if (ImGui::Button("Add Sprite Renderer") && (object->GetComponent<Graphics::SpriteRenderComponent>() == nullptr)) //if there isn't already a sprite renderer component
                {
                    object->AddComponent(new Graphics::SpriteRenderComponent(1.0, 1.0));
                }
                ImGui::EndPopup();
            }
        }
        ImGui::End();
    }
}