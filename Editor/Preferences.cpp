#include "imgui.h"
#include "imgui_internal.h"
#include "Preferences.h"
#include <iostream>

bool isOpen = false;
//bool test = true;
int a = 1;


void Editor::Preferences::TogglePreferences() {

    isOpen = !isOpen;
    input = 0;
    storedInput = '0';

}

void Editor::Preferences::DisplayPreferences() {

    static ImGuiTableFlags flags = ImGuiTableFlags_Borders | ImGuiTableFlags_Resizable | ImGuiTableFlags_ContextMenuInBody | ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_NoHostExtendX;

    //printf("%d", storedInput);
    if (isOpen) {

        if (ImGui::Begin("Preferences"))
        {
            ImGui::Text("User Preferences & Settings");
            
            editShortcuts.DisplayEditShortcuts();



        }
        ImGui::End();
        /*
        ImGui::Begin("Preferences", nullptr);
        ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x -300, 200), ImGuiCond_Always, ImVec2(1.0f, 0.0f));
        if (ImGui::Button("X", ImVec2(20, 20))) {
            isOpen = false;
        }
        ImGui::Text("hi");
        ImGui::End();
        */
    }
    else {
        
    }
    
}
