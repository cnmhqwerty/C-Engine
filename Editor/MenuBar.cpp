#include "imgui.h"
#include "MenuBar.h"
#include "imgui_stdlib.h"
#include <iostream>
#include <fstream>
#include <String>
#include "Editor.h"
#include "SceneWindowManager.h"

std::string testString = "hie";

void Editor::MenuBar::RenderMenuBar(){

    if (ImGui::BeginMainMenuBar()) {
        
        FileDropdown();
        EditDropdown();
        AssetsDropdown();
        SettingsDropdown();
        ViewDropdown();
        HelpDropdown();
        PlayDropdown();

        ImGui::EndMainMenuBar();
    }
}

//each menu bar dropdown is its own function here:

void Editor::MenuBar::FileDropdown() {

    //File >
    if (ImGui::BeginMenu("File")) {

        //New
        if (ImGui::MenuItem("New", SetShortcutText(0).c_str())) {
            printf("NEW!\n");
        }

        //Open
        if (ImGui::MenuItem("Open", SetShortcutText(1).c_str())) {
            hierarchy.open();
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
        if (ImGui::MenuItem("Save", SetShortcutText(2).c_str())) {
            hierarchy.saveMenuOpen = true;
            printf("SAVE!\n");
        }

        //Save As
        if (ImGui::MenuItem("Save As", SetShortcutText(3).c_str())) {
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
        if (ImGui::MenuItem("Undo", SetShortcutText(4).c_str())) {
            if (!undoStack->IsEmpty()) 
            {
                undoStack->ReturnTop()->Undo();
                redoStack->Add(undoStack->ReturnAndRemove());
                printf("UNDO!\n");//-----------------------------------------------------------------------------------------
            }
        }

        //Undo
        if (ImGui::MenuItem("Redo", SetShortcutText(5).c_str())) {
            if (!(redoStack->IsEmpty()))
            {
                redoStack->ReturnTop()->Redo();
                undoStack->Add(redoStack->ReturnAndRemove());
                printf("REDO!\n");
            }
        }

        //Undo
        if (ImGui::MenuItem("Undo History")) {
            printf("UNDO HISTORY!\n");
        }

        ImGui::Separator(); //SEPARATOR

        //Select All (Hierarchy)
        if (ImGui::MenuItem("Select All", SetShortcutText(6).c_str())) {
            printf("SELECT ALL!\n");
        }

        //Deselect All (Hierarchy)
        if (ImGui::MenuItem("Deselect All", SetShortcutText(7).c_str())) {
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
        if (ImGui::MenuItem("Cut", SetShortcutText(8).c_str())) {
            printf("CUT!\n");
        }

        //Copy
        if (ImGui::MenuItem("Copy", SetShortcutText(9).c_str())) {
            printf("COPY!\n");
        }

        //Paste
        if (ImGui::MenuItem("Paste", SetShortcutText(10).c_str())) {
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
        if (ImGui::MenuItem("Preferences", SetShortcutText(11).c_str())) {
            preferences.TogglePreferences();
            printf("PREFERENCES!\n");
        }

        //Project Settings
        if (ImGui::MenuItem("Project Settings", SetShortcutText(12).c_str())) {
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
        if (ImGui::BeginMenu("Layout"))
        {
            //printf("LAYOUT!\n");
            layout.DisplayLayouts();
            ImGui::EndMenu();
        }

        ImGui::EndMenu();
    }

}

void Editor::MenuBar::HelpDropdown() {

    //Help >
    if (ImGui::BeginMenu("Help")) {

        //Help
        if (ImGui::MenuItem("Help", SetShortcutText(13).c_str())) {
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

void Editor::MenuBar::PlayDropdown() {
    if (ImGui::BeginMenu("Play")) {

        if (ImGui::MenuItem("Start")) {
            std::cout << "Start" << std::endl;

            Editor::SceneWindowManager::OpenPlayWindow();
        }
        if (ImGui::MenuItem("Stop")) {
            std::cout << "Stop" << std::endl;

            Editor::SceneWindowManager::ClosePlayWindow();
        }
        if (ImGui::MenuItem("Pause")) {
            std::cout << "Pause" << std::endl;

            Editor::SceneWindowManager::PausePlayWindow();
        }
        ImGui::EndMenu();
    }

}

std::string Editor::MenuBar::SetShortcutText(int optionID) {
    
    std::string shortcutText = "";
    std::string readShortcutsContent = "";
    char savedShortcut[4];
    std::string CtrlString = "";
    std::string ShiftString = "";
    std::string AltString = "";
    std::string CharString = "";
    std::ifstream readShortcuts("shortcuts.txt");

    // Check file was found
    if (!readShortcuts.is_open()) { return ""; }

    readShortcuts >> readShortcutsContent;

    savedShortcut[0] = readShortcutsContent[(optionID * 14)]; //CTRL
    savedShortcut[1] = readShortcutsContent[(optionID * 14) + 1]; //SHIFT
    savedShortcut[2] = readShortcutsContent[(optionID * 14) + 2]; //ALT
    savedShortcut[3] = readShortcutsContent[(optionID * 14) + 3]; //CHAR

    if (savedShortcut[0] == '1') {
        CtrlString = "Ctrl + ";
    }
    else {
        CtrlString = "";
    }

    if (savedShortcut[1] == '1') {
        ShiftString = "Shift + ";
    }
    else {
        ShiftString = "";
    }

    if (savedShortcut[2] == '1') {
        AltString = "Alt + ";
    }

    CharString = toupper(savedShortcut[3]);

    shortcutText = CtrlString + ShiftString + AltString + CharString;
    
    return shortcutText;
}
