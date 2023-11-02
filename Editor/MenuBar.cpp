#include "imgui.h"
#include "MenuBar.h"
#include <iostream>
#include "Hierarchy.h"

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

Editor::Hierarchy mbHierarchy;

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
                printf("PROJECT 1!\n");
            }

            if (ImGui::MenuItem("Project 2"))
            {
                printf("PROJECT 2!\n");
            }

            if (ImGui::MenuItem("Project 3"))
            {
                printf("PROJECT 3!\n");
            }


            if (ImGui::MenuItem("Project 4"))
            {
                printf("PROJECT 4!\n");
            }


            if (ImGui::MenuItem("Project 5"))
            {
                printf("PROJECT 5!\n");
            }


            if (ImGui::MenuItem("Project 6"))
            {
                printf("PROJECT 6!\n");
            }


            if (ImGui::MenuItem("Project 7"))
            {
                printf("PROJECT 7!\n");
            }


            if (ImGui::MenuItem("Project 8"))
            {
                printf("PROJECT 8!\n");
            }


            if (ImGui::MenuItem("Project 9"))
            {
                printf("PROJECT 9!\n");
            }


            if (ImGui::MenuItem("Project 10"))
            {
                printf("PROJECT 10!\n");
            }

            ImGui::EndMenu();
        }

        ImGui::Separator(); //SEPARATOR

        //Save
        if (ImGui::MenuItem("Save", "Ctrl + S")) {
            mbHierarchy.save();
            printf("SAVE!\n");
        }

        //Save As
        if (ImGui::MenuItem("Save As", "Ctrl + Shift + S")) {
            printf("SAVE AS!\n");
        }

        ImGui::Separator(); //SEPARATOR

        //Exit
        if (ImGui::MenuItem("Exit", "Alt + F4")) {
            printf("EXIT!\n");
        }

        ImGui::EndMenu();
    }

}

void Editor::MenuBar::EditDropdown() {

    //Edit >
    if (ImGui::BeginMenu("Edit")) {

        //Undo
        if (ImGui::MenuItem("Undo", "Ctrl + Z")) {
            printf("UNDO!\n");
        }

        //Undo
        if (ImGui::MenuItem("Redo", "Ctrl + Y")) {
            printf("REDO!\n");
        }

        //Undo
        if (ImGui::MenuItem("Undo History")) {
            printf("UNDO HISTORY!\n");
        }

        ImGui::Separator(); //SEPARATOR

        //Select All (Hierarchy)
        if (ImGui::MenuItem("Select All", "Ctrl + A")) {
            printf("SELECT ALL!\n");
        }

        //Deselect All (Hierarchy)
        if (ImGui::MenuItem("Deselect All", "Ctrl + D")) {
            printf("DESELECT ALL!\n");
        }

        //Collapse All (Hierarchy)
        if (ImGui::MenuItem("Collapse All")) {
            printf("COLLAPSE ALL!\n");
        }

        //Minimise All (Hierarchy)
        if (ImGui::MenuItem("Minimise All")) {
            printf("MINIMISE ALL!\n");
        }

        ImGui::Separator(); //SEPARATOR

        //Cut
        if (ImGui::MenuItem("Cut", "Ctrl + X")) {
            printf("CUT!\n");
        }

        //Copy
        if (ImGui::MenuItem("Copy", "Ctrl + C")) {
            printf("COPY!\n");
        }

        //Paste
        if (ImGui::MenuItem("Paste", "Ctrl + V")) {
            printf("PASTE!\n");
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
                printf("OPTION 1!\n");
            }

            if (ImGui::MenuItem("Option 2"))
            {
                printf("OPTION 2!\n");
            }

            if (ImGui::MenuItem("Option 3"))
            {
                printf("OPTION 3!\n");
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
        if (ImGui::MenuItem("Preferences", "Ctrl + P")) {
            preferences.TogglePreferences();
            printf("PREFERENCES!\n");
        }

        //Project Settings
        if (ImGui::MenuItem("Project Settings", "Ctrl + Shift + P")) {
            printf("PROJECT SETTINGS!\n");
        }

        ImGui::EndMenu();
    }

}

void Editor::MenuBar::ViewDropdown() {

    //View >
    if (ImGui::BeginMenu("View")) {

        //Panels
        if (ImGui::MenuItem("Panels")) {
            printf("PANELS!\n");
        }

        //Layout
        if (ImGui::MenuItem("Layout")) {
            printf("LAYOUT!\n");
        }

        ImGui::EndMenu();
    }

}

void Editor::MenuBar::HelpDropdown() {

    //Help >
    if (ImGui::BeginMenu("Help")) {

        //Help
        if (ImGui::MenuItem("Help", "Ctrl + Alt + H")) {
            printf("HELP!\n");
        }

        //About
        if (ImGui::MenuItem("About")) {
            printf("ABOUT!\n");
        }

        //Documentation
        if (ImGui::MenuItem("Documentation")) {
            printf("DOCUMENTATION!\n");
        }


        ImGui::EndMenu();
    }

}
