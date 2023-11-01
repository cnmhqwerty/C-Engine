#include "imgui.h"
#include "imgui_internal.h"
#include "Preferences.h"
#include <iostream>
#include "EditShortcuts.h"


/*

originally, editShortcuts was declared in header file
but TogglePreferences() and DisplayPreferences() both
ended up using multiple instances? so its declared in
here globally now.

need to fix by putting it in constructor

*/

bool isOpen = false;
Editor::EditShortcuts editShortcuts;
//bool test = true;
int a = 1;



void Editor::Preferences::TogglePreferences() {
    printf("TOGGLE PREFERENCES CALLED");
    isOpen = !isOpen;
    input = 0;
    storedInput = '0';
    editShortcuts.UpdateValues(-1);
}

void Editor::Preferences::DisplayPreferences() {

    static ImGuiTableFlags flags = ImGuiTableFlags_Borders | ImGuiTableFlags_Resizable | ImGuiTableFlags_ContextMenuInBody | ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_NoHostExtendX;

    //printf("%d", storedInput);
    if (isOpen) {

        if (ImGui::Begin("Preferences"))
        { 

            ImGui::Text("User Preferences & Settings");
            
            editShortcuts.DisplayEditShortcuts();

            if (ImGui::CollapsingHeader("Graphics Settings")) {
            }
            if (ImGui::CollapsingHeader("Audio Settings")) {
            }
            if (ImGui::CollapsingHeader("Colors")) {
            }
            if (ImGui::CollapsingHeader("hiiiii :3")){
            }

            if (ImGui::CollapsingHeader("hii hi hiiiii =3")) {
            }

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
