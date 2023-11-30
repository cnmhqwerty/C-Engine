#include "Inspector.h"
#include "Hierarchy.h"
#include "Editor.h"
#include "../Runtime/GameObject.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <EditorUtil.h>
#include <EditVariables.h>
//#include <PhysicsWorld.cpp>
//#include <Physics.h>

using namespace Editor;
Runtime::GameObject* object;

void Inspector::RunInspector(EditorUtil& values) {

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
                    ImGui::InputFloat("Y:", &transformComp->m_yPos);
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

                    std::wstring spriteDestinationFolder = values.destinationFolder;
                    spriteDestinationFolder += L"Images";
                    std::vector<std::wstring> contextMenuItems = values.ListFilesInFolderAsVector(spriteDestinationFolder);
                    static char searchBuffer[256] = "";
                    ImGui::InputText("-", searchBuffer, sizeof(searchBuffer));

                    // Check if mouse is on the search box. Then check if the right button is clicked. If it has, open the context menu.
                    if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(1))
                        ImGui::OpenPopup("SearchBarContextMenu");

                    //ImGui::SameLine();

                    if (ImGui::BeginPopup("SearchBarContextMenu"))
                    {
                        ImGui::BeginChild("ContextChild", ImVec2(200, contextMenuItems.size() * ImGui::GetTextLineHeightWithSpacing()), true);

                        for (const auto& menuItem : contextMenuItems)
                        {
                            std::string narrowMenuItem(menuItem.begin(), menuItem.end());

                            if (ImGui::Selectable(narrowMenuItem.c_str()))
                            {
                                std::wcout << L"Selected file: " << menuItem << std::endl;

                                // Set the selected item in the search buffer
                                strcpy_s(searchBuffer, sizeof(searchBuffer), narrowMenuItem.c_str());

                                ImGui::CloseCurrentPopup();
                            }
                        }

                        ImGui::EndChild();
                        ImGui::EndPopup();
                    }       //end of texture search dropdown
                }
                //if (dynamic_cast<Physics::Box2dComponent*>(comp)) {
                    // Is Transform component
                    //Physics::Box2dComponent* box2dComp = dynamic_cast<Physics::Box2dComponent*>(comp);
                    //ImGui::SeparatorText("Physics Box2D");
                    //ImGui::Checkbox("Box 2D", box2dComp->);
                    //inputBox.InputVar();
                    //inputBox2.InputVar();
                    //ImGui::Checkbox("World Gravity", &values.WorldGravity);
                //}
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
                    if (ImGui::Button("Add Physics Box2D") /* && (object->GetComponent<Physics::Box2dComponent>() == nullptr)*/) //if there isn't already a sprite renderer component
                    {
                        //object->AddComponent(new Physics::Box2dComponent(1.0, 1.0,true,1.0,1.0));
                        cout << "should add box2d" << endl;
                    }
                    if (ImGui::Button("Add Physics Rigidbody") /* && (object->GetComponent<Physics::Box2dComponent>() == nullptr)*/) //if there isn't already a sprite renderer component
                    {
                        //object->AddComponent(new Physics::Box2dComponent(1.0, 1.0,true,1.0,1.0));
                        cout << "should add Rigidbody" << endl;
                    }
                ImGui::EndPopup();
            }
        }
        ImGui::End();
    }
}