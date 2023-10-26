#include "Hierarchy.h"

#include <iostream>
#include <vector>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "Editor.h"

using namespace Editor;

std::vector<hierarchy_objects> objects;
std::vector<hierarchy_objects> tempObjects;
int count = 0;

hierarchy::hierarchy()
{
    if (ImGui::Begin("Hierarchy"))
    {
        ImGui::SeparatorText("Tools");
        if (ImGui::Button("Add Object")) {
            count++;
            objects.emplace_back("object" + std::to_string(count));
        }

        unsigned int obSize = objects.size();

        ImGui::SeparatorText("Objects");
        static int selected = -1;
        tempObjects = objects;
        for (unsigned int n = 0; n < obSize; n++)
        {
            /*if (ImGui::TreeNode((objects[i].name + std::to_string(i)).c_str()))
            {
                ImGui::TreePop();
            }*/
            {
                if (ImGui::Selectable(objects[n].name.c_str(), selected == n))
                    selected = n;
                if (ImGui::BeginPopupContextItem()) // <-- use last item id as popup id
                {
                    selected = n;
                    ImGui::Text("This a popup for \"%s\"!", objects[n].name.c_str());
                    if (ImGui::Button("Remove Object"))
                        tempObjects.erase(tempObjects.begin() + n);
                    ImGui::EndPopup();
                }
                ImGui::SetItemTooltip("Right-click to open popup");
            }
        }
        objects = tempObjects;
    }
        ImGui::End();
}

hierarchy::~hierarchy()
{
}