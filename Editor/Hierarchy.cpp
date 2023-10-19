#include "MenuBar.h" ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////TEST
#include "EditVariables.h"
#include "Editor.h"
#include "Hierarchy.h"
#include "Audio.h"
#include <iostream>
#include <vector>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "Editor.h"


//Editor::MenuBar menuBar; ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////TEST
extern Editor::EditVariables editVar;
using namespace Editor;

std::vector<hierarchy_objects> objects;

hierarchy::hierarchy()
{
    if (ImGui::Begin("Hierarchy"))
    {
        unsigned int obSize = objects.size();

        //menuBar.RenderMenuBar();////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////TEST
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

        //editVar.InputVar();
        //Audio
        
       // Audio::Audio();
            //clicked++;
            //std::cout << clicked;
        if (ImGui::Button("Remove Object"))
            objects.pop_back();

            //clicked--;
            //std::cout << clicked;
        
    }
        ImGui::End();
}

hierarchy::~hierarchy()
{
}