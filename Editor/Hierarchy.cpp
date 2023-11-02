#include "Editor.h"
#include "Hierarchy.h"
#include <vector>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include <fstream>

using namespace Editor;

std::vector<hierarchy_objects> objects;
std::vector<hierarchy_objects> tempObjects;
int count = 0;

void Hierarchy::runHierarchy()
{
    if (ImGui::Begin("Hierarchy"))
    {
        ImGui::SeparatorText("Tools");
        if (ImGui::Button("Add Object")) {
            count++;
            objects.emplace_back("object" + std::to_string(count));
        }
        
        ImGui::SeparatorText("Objects");
        static int selected = -1;
        static ImGuiTreeNodeFlags base_flags = ImGuiTreeNodeFlags_OpenOnDoubleClick;
        tempObjects = objects;
        for (unsigned int n = 0; n < objects.size(); n++)
        {                
                    static int selection_mask = (1 << 2);
                    int node_clicked = -1;
                        // Disable the default "open on single-click behavior" + set Selected flag according to our selection.
                        // To alter selection we use IsItemClicked() && !IsItemToggledOpen(), so clicking on an arrow doesn't alter selection.
                        ImGuiTreeNodeFlags node_flags = base_flags;
                        const bool is_selected = (selection_mask & (1 << n)) != 0;
                        if (is_selected)
                            node_flags |= ImGuiTreeNodeFlags_Selected;
                            bool node_open = ImGui::TreeNodeEx((void*)(intptr_t)n, node_flags, objects[n].name.c_str(), n);
                            if (ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen())
                                node_clicked = n;
                            if (ImGui::BeginPopupContextItem()) // <-- use last item id as popup id
                                {
                                    ImGui::Text("This a popup for \"%s\"!", objects[n].name.c_str());
                                    if (ImGui::Button("Remove Object"))
                                        tempObjects.erase(tempObjects.begin() + n);
                                    ImGui::EndPopup();
                                }
                            ImGui::SetItemTooltip("Right-click to open popup");
                            if (node_open)
                            {
                                if (ImGui::Selectable("Blah blah\nBlah Blah"), selected == n) {
                                    selected = n;
                                }node_clicked = n; if (ImGui::BeginPopupContextItem()) // <-- use last item id as popup id
                                {
                                    ImGui::Text("This a popup for \"%s\"!", objects[n].name.c_str());
                                    if (ImGui::Button("Remove Object"))
                                        std::cout << "removed" << std::endl;
                                    ImGui::EndPopup();
                                }
                                ImGui::TreePop();
                            }
                        
        }
        objects = tempObjects;
    }
        ImGui::End();
}

Hierarchy::~Hierarchy()
{
}

void Hierarchy::save() {

    std::ofstream outputFile("objects.txt");
    std::string content;

    //update characters
    for (unsigned int n = 0; n < objects.size(); n++)
    {
        content += objects[n].name.c_str();
    }

    std::cout << content << std::endl;

    if (outputFile.is_open()) {
        outputFile << content;
        outputFile.close();
    }

}

void Hierarchy::open() {

    std::ofstream inputFile("objects.txt");
    std::string content;

    if (inputFile.is_open()) {
        //inputFile >> content;
        inputFile.close();
    }

}