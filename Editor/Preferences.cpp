#include "imgui.h"
#include "imgui_internal.h"
#include "Preferences.h"
#include <iostream>

bool isOpen = false;



void Editor::Preferences::TogglePreferences() {

    isOpen = !isOpen;

}

void Editor::Preferences::DisplayPreferences() {
    
    if (isOpen) {

        ImGui::Begin("Preferences", nullptr);
        ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x - 30, 10), ImGuiCond_Always, ImVec2(1.0f, 0.0f));
        if (ImGui::Button("X", ImVec2(20, 20))) {
            isOpen = false;
        }
        ImGui::Text("hi");
        ImGui::End();

    }
    else {
        
    }
    
}
