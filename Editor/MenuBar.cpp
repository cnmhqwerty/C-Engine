#include "imgui.h"
#include "MenuBar.h"
#include <iostream>

void Editor::MenuBar::RenderMenuBar(){

    if (ImGui::BeginMainMenuBar()) {
        
        FileDropdown();
        EditDropdown();
        AssetsDropdown();
        SettingsDropdown();
        ViewDropdown();
        HelpDropdown();

        ImGui::EndMainMenuBar();
    }
}

void Editor::MenuBar::FileDropdown() {

    //File >
    if (ImGui::BeginMenu("File")) {

        //New
        if (ImGui::MenuItem("New", "Ctrl + N")) {
            printf("NEW!\n");
        }

        //Open
        if (ImGui::MenuItem("Open", "Ctrl + O")) {
            printf("OPEN!\n");
        }

        //Open Recent >
        if (ImGui::BeginMenu("Open Recent"))
        {

            if (ImGui::MenuItem("Project 1"))
            {
                //PROJECT 1
            }

            if (ImGui::MenuItem("Project 2"))
            {
                //PROJECT 2
            }

            if (ImGui::MenuItem("Project 3"))
            {
                //PROJECT 3
            }

            ImGui::EndMenu();
        }

        ImGui::Separator(); //SEPARATOR

        //Save
        if (ImGui::MenuItem("Save", "Ctrl + S")) {

        }

        //Save As
        if (ImGui::MenuItem("Save As", "Ctrl + Shift + S")) {

        }

        ImGui::Separator(); //SEPARATOR

        //Exit
        if (ImGui::MenuItem("Exit", "Alt + F4")) {

        }

        ImGui::EndMenu();
    }

}

void Editor::MenuBar::EditDropdown() {

    //Edit >
    if (ImGui::BeginMenu("Edit")) {

        //Undo
        if (ImGui::MenuItem("Undo", "Ctrl + Z")) {

        }

        //Undo
        if (ImGui::MenuItem("Redo", "Ctrl + Y")) {

        }

        //Undo
        if (ImGui::MenuItem("Undo History")) {

        }

        ImGui::Separator(); //SEPARATOR

        //Select All (Hierarchy)
        if (ImGui::MenuItem("Select All", "Ctrl + A")) {

        }

        //Deselect All (Hierarchy)
        if (ImGui::MenuItem("Deselect All", "Ctrl + D")) {

        }

        //Collapse All (Hierarchy)
        if (ImGui::MenuItem("Collapse All")) {

        }

        //Minimise All (Hierarchy)
        if (ImGui::MenuItem("Minimise All")) {

        }

        ImGui::Separator(); //SEPARATOR

        //Cut
        if (ImGui::MenuItem("Cut", "Ctrl + X")) {

        }

        //Copy
        if (ImGui::MenuItem("Copy", "Ctrl + C")) {

        }

        //Paste
        if (ImGui::MenuItem("Paste", "Ctrl + V")) {

        }

        ImGui::EndMenu();
    }

}

void Editor::MenuBar::AssetsDropdown() {

    //Assets >
    if (ImGui::BeginMenu("Assets")) {

        //Create > 
        if (ImGui::BeginMenu("Create"))
        {

            if (ImGui::MenuItem("Option 1"))
            {
                //OPTION 1
            }

            if (ImGui::MenuItem("Option 2"))
            {
                //OPTION 2
            }

            if (ImGui::MenuItem("Option 3"))
            {
                //OPTION 3
            }

            ImGui::EndMenu();
        }

        ImGui::EndMenu();
    }

}

void Editor::MenuBar::SettingsDropdown() {

    //Settings >
    if (ImGui::BeginMenu("Settings")) {

        //Preferences
        if (ImGui::MenuItem("Preferences")) {

        }

        //Project Settings
        if (ImGui::MenuItem("Project Settings")) {

        }

        ImGui::EndMenu();
    }

}

void Editor::MenuBar::ViewDropdown() {

    //View >
    if (ImGui::BeginMenu("View")) {

        //Panels
        if (ImGui::MenuItem("Panels")) {

        }

        //Layout
        if (ImGui::MenuItem("Layout")) {

        }

        ImGui::EndMenu();
    }

}

void Editor::MenuBar::HelpDropdown() {

    //Help >
    if (ImGui::BeginMenu("Help")) {

        //Help
        if (ImGui::MenuItem("Help")) {

        }

        //About
        if (ImGui::MenuItem("About")) {

        }

        //Documentation
        if (ImGui::MenuItem("Documentation")) {

        }


        ImGui::EndMenu();
    }

}


