#include "imgui.h"
#include "imgui_internal.h"
#include "Preferences.h"
#include <iostream>
#include "EditShortcuts.h"
#include "EditColors.h"


/*

originally, editShortcuts was declared in header file
but TogglePreferences() and DisplayPreferences() both
ended up using multiple instances? so its declared in
here globally now.

need to fix by putting it in constructor

*/


bool isOpen;
Editor::EditShortcuts editShortcuts;
Editor::EditColors editColors;


Editor::Preferences::Preferences() {

    isOpen = false;
    std::cout << "preferences constructor ..." << std::endl;
    editColors.barColor = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
    editColors.windowBgColor = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
    editColors.textColor = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
    editColors.SyncColors(0);
    editColors.SyncColors(1);
    editColors.SyncColors(2);

}

void Editor::Preferences::TogglePreferences() {

    printf("TOGGLE PREFERENCES CALLED");
    isOpen = !isOpen;
    input = 0;
    storedInput = '0';
    editShortcuts.UpdateValues(-1);
}

void Editor::Preferences::DisplayPreferences() {


    if (isOpen) {

        
        ImGui::PushStyleColor(ImGuiCol_Header, editColors.barColor); //put these in main (push and pop styles)
        ImGui::PushStyleColor(ImGuiCol_WindowBg, editColors.windowBgColor);
        ImGui::PushStyleColor(ImGuiCol_Text, editColors.textColor);

        if (ImGui::Begin("Preferences"))
        { 

            ImGui::Text("User Preferences & Settings");
            
            editShortcuts.DisplayEditShortcuts();

            if (ImGui::CollapsingHeader("Graphics Settings")) {
            }
            if (ImGui::CollapsingHeader("Audio Settings")) {
            }
            if (ImGui::CollapsingHeader("Colors")) {

                editColors.DisplayEditColors();



            }
            if (ImGui::CollapsingHeader("hiiiiSTEVE :3")){
            }

            if (ImGui::CollapsingHeader("hii hi hiiiii =3")) {
            }

        }
        ImGui::PopStyleColor();
        ImGui::PopStyleColor();
        ImGui::PopStyleColor();
        ImGui::End();

    }
    else {
        
    }
    
}
