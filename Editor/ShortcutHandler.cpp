#include "ShortcutHandler.h"
#include "imgui.h"
#include "Preferences.h"
#include <fstream>
#include <string>

/*
todo:
- fix constructor
- define 'ImGuiIO& io' in constructor once
*/

/*
Editor::ShortcutHandler::ShortcutHandler() : io2(ImGui::GetIO()) {

}
*/


void Editor::ShortcutHandler::ManageShortcuts() {
    Ctrl();
    CtrlShift();
    CtrlShiftAlt();
    CtrlAlt();
    Alt();

    SCHFile();
    SCHEdit();
    SCHAssets();
    SCHSettings();
    SCHView();
    SCHHelp();
    SCHOther();

    if (CheckShortcut(7)) {

    }

}

//Ctrl / Shift / Alt functions:

//check that ctrl etc are checking for the button itself, as well as if that button is in the saved shortcut string.

bool Editor::ShortcutHandler::Ctrl() {
    ImGuiIO& io = ImGui::GetIO();
    if (io.KeyCtrl && !io.KeyShift && !io.KeyAlt) {
        //printf("CTRL\n");
        return 1;
    }
    else {
        return 0;
    }
}

bool Editor::ShortcutHandler::CtrlShift() {
    ImGuiIO& io = ImGui::GetIO();
    if (io.KeyCtrl && io.KeyShift && !io.KeyAlt) {
        //printf("CTRL SHIFT\n");
        return 1;
    }
    else {
        return 0;
    }
}

bool Editor::ShortcutHandler::CtrlShiftAlt() {
    ImGuiIO& io = ImGui::GetIO();
    if (io.KeyCtrl && io.KeyShift && io.KeyAlt) {
        //printf("CTRL SHIFT ALT\n");
        return 1;
    }
    else {
        return 0;
    }
}

bool Editor::ShortcutHandler::Shift() {
    ImGuiIO& io = ImGui::GetIO();
    if (!io.KeyCtrl && io.KeyShift && !io.KeyAlt) {
        //printf("ALT\n");
        return 1;
    }
    else {
        return 0;
    }
}

bool Editor::ShortcutHandler::ShiftAlt() {
    ImGuiIO& io = ImGui::GetIO();
    if (!io.KeyCtrl && io.KeyShift && io.KeyAlt) {
        //printf("ALT\n");
        return 1;
    }
    else {
        return 0;
    }
}

bool Editor::ShortcutHandler::CtrlAlt() {
    ImGuiIO& io = ImGui::GetIO();
    if (io.KeyCtrl && !io.KeyShift && io.KeyAlt) {
        //printf("CTRL ALT\n");
        return 1;
    }
    else {
        return 0;
    }
}

bool Editor::ShortcutHandler::Alt() {
    ImGuiIO& io = ImGui::GetIO();
    if (!io.KeyCtrl && !io.KeyShift && io.KeyAlt) {
        //printf("ALT\n");
        return 1;
    }
    else {
        return 0;
    }
}

//Shortcuts sorted by menubar dropdown

void Editor::ShortcutHandler::SCHFile() {
    ImGuiIO& io = ImGui::GetIO();

    if (Ctrl() && ImGui::IsKeyPressed(ImGuiKey_N)) {
        printf("NEW\n");
    }

    if (Ctrl() && ImGui::IsKeyPressed(ImGuiKey_O)) {
        printf("OPEN\n");
    }

                    //open recent:
                    if (Alt() && ImGui::IsKeyPressed(ImGuiKey_1)) {
                        printf("PROJECT 1\n");
                    }

                    if (Alt() && ImGui::IsKeyPressed(ImGuiKey_2)) {
                        printf("PROJECT 2\n");
                    }

                    if (Alt() && ImGui::IsKeyPressed(ImGuiKey_3)) {
                        printf("PROJECT 3\n");
                    }

                    if (Alt() && ImGui::IsKeyPressed(ImGuiKey_4)) {
                        printf("PROJECT 4\n");
                    }

                    if (Alt() && ImGui::IsKeyPressed(ImGuiKey_5)) {
                        printf("PROJECT 5\n");
                    }

                    if (Alt() && ImGui::IsKeyPressed(ImGuiKey_6)) {
                        printf("PROJECT 6\n");
                    }

                    if (Alt() && ImGui::IsKeyPressed(ImGuiKey_7)) {
                        printf("PROJECT 7\n");
                    }

                    if (Alt() && ImGui::IsKeyPressed(ImGuiKey_8)) {
                        printf("PROJECT 8\n");
                    }

                    if (Alt() && ImGui::IsKeyPressed(ImGuiKey_9)) {
                        printf("PROJECT 9\n");
                    }

                    if (Alt() && ImGui::IsKeyPressed(ImGuiKey_0)) {
                        printf("PROJECT 10\n");
                    }

    if (Ctrl() && ImGui::IsKeyPressed(ImGuiKey_S)) {
        printf("SAVE\n");
    }

    if (CtrlShift() && ImGui::IsKeyPressed(ImGuiKey_S)) {
        printf("SAVE AS\n");
    }

}

void Editor::ShortcutHandler::SCHEdit() {
    ImGuiIO& io = ImGui::GetIO();

    if (Ctrl() && ImGui::IsKeyPressed(ImGuiKey_Z)) {
        printf("UNDO\n");
    }

    if (Ctrl() && ImGui::IsKeyPressed(ImGuiKey_Y)) {
        printf("REDO\n");
    }

    if (Ctrl() && ImGui::IsKeyPressed(ImGuiKey_A)) {
        printf("SELECT ALL\n");
    }

    if (Ctrl() && ImGui::IsKeyPressed(ImGuiKey_D)) {
        printf("DESELECT ALL\n");
    }

    if (Ctrl() && ImGui::IsKeyPressed(ImGuiKey_X)) {
        printf("CUT\n");
    }

    if (Ctrl() && ImGui::IsKeyPressed(ImGuiKey_C)) {
        printf("COPY\n");
    }

    if (Ctrl() && ImGui::IsKeyPressed(ImGuiKey_V)) {
        printf("PASTE\n");
    }
}

void Editor::ShortcutHandler::SCHAssets() {
    ImGuiIO& io = ImGui::GetIO();

    //need to figure out assets options popup/menu dropdown

}

void Editor::ShortcutHandler::SCHSettings() {
    ImGuiIO& io = ImGui::GetIO();

    if (Ctrl() && ImGui::IsKeyPressed(ImGuiKey_P)) {
        preferences.TogglePreferences();
        printf("PREFERENCES\n");
    }

    if (CtrlShift() && ImGui::IsKeyPressed(ImGuiKey_P)) {
        printf("PROJECT SETTINGS\n");
    }
}

void Editor::ShortcutHandler::SCHView() {
    ImGuiIO& io = ImGui::GetIO();
}

void Editor::ShortcutHandler::SCHHelp() {
    ImGuiIO& io = ImGui::GetIO();

    if (CtrlAlt() && ImGui::IsKeyPressed(ImGuiKey_H)) {
        printf("HELP\n");
    }
}

void Editor::ShortcutHandler::SCHOther() {
    ImGuiIO& io = ImGui::GetIO();
}

bool Editor::ShortcutHandler::getSavedShortcut(int optionID) {

    std::ifstream inputFile("shortcuts.txt");
    std::string content;
    if (inputFile.is_open()) {

        //set content string to inputFile contents
        inputFile >> content;
        //std::cout << content << std::endl;

        inputFile.close();
    }
    else {
        printf("Cant open file");
    }

    //update characters
    /*
    content[(optionID * 14)] = ctrl ? '1' : '0';
    content[(optionID * 14) + 1] = shift ? '1' : '0';
    content[(optionID * 14) + 2] = alt ? '1' : '0';
    content[(optionID * 14) + 3] = 'n';
    */
    return 0;
}

bool Editor::ShortcutHandler::CheckShortcut(int optionID) {
    
    bool CSA = false;

    std::ifstream boolContent("shortcuts.txt");
    std::ifstream keyCharContent("shortcuts.txt");
    std::string boolString;
    std::string keyCharString;
    char keyChar;

    if (boolContent.is_open()) {

        int startPosition = optionID * 14;

        boolContent.seekg(startPosition);

        char boolCharArray[4];
        boolContent.read(boolCharArray, 3);

        if (boolContent.gcount() == 3) {
            boolCharArray[3] = '\0';
            boolString = boolCharArray;
        }
    }

    if (keyCharContent.is_open()) {

        keyCharContent >> keyCharString;
        keyChar = keyCharString[(optionID * 14)+ 3];

        keyCharContent.close();

    }

    std::cout << keyChar << std::endl;

    
    if (boolString == "000") {
        CSA = true;
    }
    else if (boolString == "001") {
        CSA = Alt();
    }
    else if (boolString == "010") {
        CSA = Shift();
    }
    else if (boolString == "011") {
        CSA = ShiftAlt();
    }
    else if (boolString == "100") {
        CSA = Ctrl();
    }
    else if (boolString == "101") {
        CSA = CtrlAlt();
    }
    else if (boolString == "110") {
        CSA = CtrlShift();
    }
    else if (boolString == "111") {
        CSA = CtrlShiftAlt();
    }


    if (CSA) {
        printf("CSA TRUE\n");

    }

    //std::cout << boolString << std::endl;
    
    return 0;
}