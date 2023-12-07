#include "ShortcutHandler.h"
#include "imgui.h"
#include "imgui_stdlib.h"
#include <fstream>
#include <string>
#include <map>
#include "Editor.h"
/*
todo:
- fix constructor
- define 'ImGuiIO& io' in constructor once (not that important anymore)
- rebuild keyboard input system - mapping isnt ideal
- check that the same shortcut hasnt been created twice
- functions are being called every frame bc CheckShortcuts() is checked every frame
        - need to make sure the function is only called once. even with a new library it would still check every frame
        - still need to compare keyboard input to char
*/

/*
Editor::ShortcutHandler::ShortcutHandler() : io2(ImGui::GetIO()) {

}
*/

//temporary map
std::map<ImGuiKey, char> keyMap;
bool pauseInput = false;
//static Editor::Hierarchy hierarchy;

Editor::ShortcutHandler::ShortcutHandler(Stack* undo, Stack* redo) : undoStack(undo), redoStack(redo) {}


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

    /*CHECKSHORTCUT: Actual shortcut code
    * Checks if the correct keys for each
    * shortcut are currently being pressed
    * 
    * IF TRUE - call shortcut functions or
    * whatever you want the shortcut to do
    * */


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

    if (CheckShortcut(0)) { //new
        std::cout << "keyboard shortcut: new" << std::endl;
    }
    if (CheckShortcut(1)) { //open
        hierarchy.open();
        std::cout << "keyboard shortcut: open" << std::endl;
    }
    if (CheckShortcut(2)) { //save
        hierarchy.saveMenuOpen = true;
        std::cout << "keyboard shortcut: save" << std::endl;
    }
    if (CheckShortcut(3)) { //save as
        std::cout << "keyboard shortcut: save as" << std::endl;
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



}

void Editor::ShortcutHandler::SCHEdit() {
    ImGuiIO& io = ImGui::GetIO();

    if (CheckShortcut(4)) { //undo
        if (!undoStack->IsEmpty()) {
            undoStack->ReturnTop()->Undo();
            redoStack->Add(undoStack->ReturnAndRemove());
            std::cout << "keyboard shortcut: undo HERE" << std::endl; //------------------------------------------------------------------------------------------------------------
        }
    }
    if (CheckShortcut(5)) { //redo
        if (!(redoStack->IsEmpty()))
        {
            redoStack->ReturnTop()->Redo();
            undoStack->Add(redoStack->ReturnAndRemove());
            std::cout << "keyboard shortcut: redo" << std::endl;
        }
    }
    if (CheckShortcut(6)) { //select all
        std::cout << "keyboard shortcut: select all" << std::endl;
    }
    if (CheckShortcut(7)) { //deselect all
        std::cout << "keyboard shortcut: deselect all" << std::endl;
    }
    if (CheckShortcut(8)) { //cut
        std::cout << "keyboard shortcut: cut" << std::endl;
    }
    if (CheckShortcut(9)) { //copy
        std::cout << "keyboard shortcut: copy" << std::endl;
    }
    if (CheckShortcut(10)) { //paste
        std::cout << "keyboard shortcut: paste" << std::endl;
    }
}

void Editor::ShortcutHandler::SCHAssets() {
    ImGuiIO& io = ImGui::GetIO();

    //need to figure out assets options popup/menu dropdown

}

void Editor::ShortcutHandler::SCHSettings() {
    ImGuiIO& io = ImGui::GetIO();

    if (CheckShortcut(11)) { // preferences
        preferences.TogglePreferences();
        cout << "keyboard shortcut: preferences" << std::endl;
    }

    if (CheckShortcut(12)) { //project settings
        std::cout << "keyboard shortcut: project settings" << std::endl;
    }
}

void Editor::ShortcutHandler::SCHView() {
    ImGuiIO& io = ImGui::GetIO();
}

void Editor::ShortcutHandler::SCHHelp() {
    ImGuiIO& io = ImGui::GetIO();

    if (CheckShortcut(13)) { // help
        std::cout << "keyboard shortcut: help" << std::endl;
    }
}

void Editor::ShortcutHandler::SCHOther() {
    ImGuiIO& io = ImGui::GetIO();
}

/* 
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
    
    content[(optionID * 14)] = ctrl ? '1' : '0';
    content[(optionID * 14) + 1] = shift ? '1' : '0';
    content[(optionID * 14) + 2] = alt ? '1' : '0';
    content[(optionID * 14) + 3] = 'n';
    
    return 0;
}
*/


bool Editor::ShortcutHandler::CheckShortcut(int optionID) {
    ImGuiIO& io = ImGui::GetIO();

    /*
    
    Check if a shortcut is being pressed
    
    */

    bool CSA = false; //is correct ctrl/shift/alt combination pressed

    std::ifstream boolContent("shortcuts.txt"); //file to read for CSA bool
    std::ifstream keyCharContent("shortcuts.txt"); //file to read for shortcut key character
    //strings to write files to
    std::string boolString;
    std::string keyCharString;
    //char for individual character so it can be compared properly
    char keyChar;

    if (boolContent.is_open()) {

        int startPosition = optionID * 14;

        //change start position
        boolContent.seekg(startPosition);

        char boolCharArray[4];
        boolContent.read(boolCharArray, 3);

        //
        if (boolContent.gcount() == 3) {
            boolCharArray[3] = '\0';
            boolString = boolCharArray;
        }
    }

    if (keyCharContent.is_open()) {

        //set keyChar
        keyCharContent >> keyCharString;
        keyChar = keyCharString[(optionID * 14) + 3];
        
        keyCharContent.close();

    }

    //std::cout << keyChar << std::endl;

    //set CSA to true if correct combination of ctrl/shift/alt is pressed:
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


        
        keyMap[ImGuiKey_1] = '1';
        keyMap[ImGuiKey_2] = '2';
        keyMap[ImGuiKey_3] = '3';
        keyMap[ImGuiKey_4] = '4';
        keyMap[ImGuiKey_5] = '5';
        keyMap[ImGuiKey_6] = '6';
        keyMap[ImGuiKey_7] = '7';
        keyMap[ImGuiKey_8] = '8';
        keyMap[ImGuiKey_9] = '9';
        keyMap[ImGuiKey_0] = '0';

        keyMap[ImGuiKey_Q] = 'q';
        keyMap[ImGuiKey_W] = 'w';
        keyMap[ImGuiKey_E] = 'e';
        keyMap[ImGuiKey_R] = 'r';
        keyMap[ImGuiKey_T] = 't';
        keyMap[ImGuiKey_Y] = 'y';
        keyMap[ImGuiKey_U] = 'u';
        keyMap[ImGuiKey_I] = 'i';
        keyMap[ImGuiKey_O] = 'o';
        keyMap[ImGuiKey_P] = 'p';

        keyMap[ImGuiKey_A] = 'a';
        keyMap[ImGuiKey_S] = 's';
        keyMap[ImGuiKey_D] = 'd';
        keyMap[ImGuiKey_F] = 'f';
        keyMap[ImGuiKey_G] = 'g';
        keyMap[ImGuiKey_H] = 'h';
        keyMap[ImGuiKey_J] = 'j';
        keyMap[ImGuiKey_K] = 'k';
        keyMap[ImGuiKey_L] = 'l';

        keyMap[ImGuiKey_Z] = 'z';
        keyMap[ImGuiKey_X] = 'x';
        keyMap[ImGuiKey_C] = 'c';
        keyMap[ImGuiKey_V] = 'v';
        keyMap[ImGuiKey_B] = 'b';
        keyMap[ImGuiKey_N] = 'n';
        keyMap[ImGuiKey_M] = 'm';

        if (CSA && keyCharPressed(keyChar)) {
            //std::cout << keyChar << std::endl;

            return true;
        }
    
    return 0;
}


bool Editor::ShortcutHandler::keyCharPressed(char keyChar) {

    /*
    
    
    Check if a key is pressed.
    If input is not paused, then return true.
    Once it has been pressed once, pause input.
    When the key is released then unpause input.
    
    
    */
    if (pauseInput) {
        //std::cout << "Pause Input = TRUE" << std::endl;
    }
    else {
        //std::cout << "Pause Input = false" << std::endl;
    }
    ImGuiIO& io = ImGui::GetIO();
    for (const auto& mapping : keyMap) {
        if (mapping.second == keyChar) {
            if (!pauseInput) { //KEY PRESSED -> PAUSE INPUT AND RETURN TRUE
                if (ImGui::IsKeyPressed(mapping.first)) {
                    pauseInput = true;
                    return true;
                    
                    
                }
            }

            if (ImGui::IsKeyReleased(mapping.first)) { //KEY RELEASED -> UNPAUSE INPUT
                std::cout << "RELEASED ------------------" << std::endl;
                std::cout << "" << std::endl;
                pauseInput = false;
            }
        }
    }


    return false;
}

