#include "imgui.h"
#include "EditShortcuts.h"
#include <iostream>
#include <fstream>
#include <string>

char inputBuffer[1];

void Editor::EditShortcuts::DisplayEditShortcuts() {










    //std::cout << newChar << std::endl;

    input = 0;
    storedInput = '0';

    if (ImGui::CollapsingHeader("Keyboard Shortcuts:"))
    {
        ImGui::BulletText("Customise the keyboard shortcuts by toggling Ctrl, Shift, Alt, and then choosing a key.");

        EditFile();
        EditEdit();
        EditAssets();
        EditSettings();
        EditView();
        EditHelp();
        EditOther();

        BottomOptions();


    }

}

void Editor::EditShortcuts::CreateRow(std::string name, int optionID, bool& ctrl, bool& shift, bool& alt, char character[2]) {
    std::string ctrlString = ("##" + name + "Ctrl");
    std::string shiftString = ("##" + name + "Shift");
    std::string altString = ("##" + name + "Alt");
    std::string characterString = ("##" + name + "Character");
    std::string saveString = ("##" + name + "Save");
    std::string resetString = ("##" + name + "Reset");

    ImGui::TableNextColumn(); ImGui::Text(name.c_str());
    ImGui::TableNextColumn(); ImGui::Checkbox(("Ctrl" + ctrlString).c_str(), &ctrl);
    ImGui::TableNextColumn(); ImGui::Checkbox(("Shift" + shiftString).c_str(), &shift);
    ImGui::TableNextColumn(); ImGui::Checkbox(("Alt" + altString).c_str(), &alt);
    ImGui::TableNextColumn(); ImGui::InputTextWithHint(characterString.c_str(), "_", character, 2);

    ImGui::TableNextColumn();
    if (ImGui::Button(("Save" + saveString).c_str())) {
        WriteToShortcuts(ctrl, shift, alt, character, optionID);
    }
    ImGui::TableNextColumn();
    if (ImGui::Button(("Reset to Default" + resetString).c_str())) {
        ResetToDefault(optionID);
    }
}


void Editor::EditShortcuts::EditFile() {
    
    ImGui::SeparatorText("File: ");
    if (ImGui::BeginTable("File", 7, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg))
    {
        CreateRow("New", 0, newCtrl, newShift, newAlt, newChar);
        CreateRow("Open", 1, openCtrl, openShift, openAlt, openChar);
        CreateRow("Save", 2, saveCtrl, saveShift, saveAlt, saveChar);
        CreateRow("Save As", 3, saveAsCtrl, saveAsShift, saveAsAlt, saveAsChar);

        ImGui::EndTable();
    }
}

void Editor::EditShortcuts::EditEdit() {
    ImGui::SeparatorText("Edit: ");
    if (ImGui::BeginTable("Edit", 7, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg))
    {
        CreateRow("Undo", 4, undoCtrl, undoShift, undoAlt, undoChar);
        CreateRow("Redo", 5, redoCtrl, redoShift, redoAlt, redoChar);
        CreateRow("Select All", 6, selectAllCtrl, selectAllShift, selectAllAlt, selectAllChar);
        CreateRow("Deselect All", 7, deselectAllCtrl, deselectAllShift, deselectAllAlt, deselectAllChar);
        CreateRow("Cut", 8, cutCtrl, cutShift, cutAlt, cutChar);
        CreateRow("Copy", 9, copyCtrl, copyShift, copyAlt, copyChar);
        CreateRow("Paste", 10, pasteCtrl, pasteShift, pasteAlt, pasteChar);

        ImGui::EndTable();
    }
}

void Editor::EditShortcuts::EditAssets() {

    //ImGui::SeparatorText("Assets: ");
    if (ImGui::BeginTable("Assets", 7, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)){

        ImGui::EndTable();
    }

}

void Editor::EditShortcuts::EditSettings() {

    ImGui::SeparatorText("Settings: ");
    if (ImGui::BeginTable("Settings", 7, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {

        CreateRow("Preferences", 11, preferencesCtrl, preferencesShift, preferencesAlt, preferencesChar);
        CreateRow("Project Settings", 12, projectSettingsCtrl, projectSettingsShift, projectSettingsAlt, preferencesChar);

        ImGui::EndTable();
    }

}

void Editor::EditShortcuts::EditView() {

    //ImGui::SeparatorText("View: ");
    if (ImGui::BeginTable("View", 7, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {

        ImGui::EndTable();
    }

}

void Editor::EditShortcuts::EditHelp() {

    ImGui::SeparatorText("Help: ");
    if (ImGui::BeginTable("Help", 7, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
        
        CreateRow("Help", 13, helpCtrl, helpShift, helpAlt, helpChar);

        ImGui::EndTable();
    }

}

void Editor::EditShortcuts::EditOther() {

    //ImGui::SeparatorText("Other: ");
    if (ImGui::BeginTable("Other", 7, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {

        ImGui::EndTable();
    }

}

void Editor::EditShortcuts::BottomOptions() {

    //if (ImGui::BeginTable("Bottom Options", 7, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg))
    //{
        
        if (ImGui::Button("Reset All")) {
            ResetAll();
        }

        //ImGui::TableNextColumn();
        if (ImGui::Button("Sync")) {
            UpdateValues(-1);
        }

        ImGui::SeparatorText("");

    //}


}

void Editor::EditShortcuts::ResetToDefault(int optionID) {


    //std::cout << optionID << std::endl;

    std::string contentInput;
    std::string contentOutput;

    std::ifstream inputFile("shortcutsDefault.txt");
    if (inputFile.is_open()) {

        inputFile >> contentInput;
        inputFile.close();
    }

    std::ifstream outputFile("shortcuts.txt");
    if (outputFile.is_open()) {

        outputFile >> contentOutput;

        outputFile.close();
    }
    else {
        printf("cant open file\n");
    }

    contentOutput[(optionID * 14)] = contentInput[(optionID * 14)];
    contentOutput[(optionID * 14) + 1] = contentInput[(optionID * 14) + 1];
    contentOutput[(optionID * 14) + 2] = contentInput[(optionID * 14) + 2];
    contentOutput[(optionID * 14) + 3 ] = contentInput[(optionID * 14) + 3];

    std::ofstream outputFileWrite("shortcuts.txt");

    if (outputFileWrite.is_open()) {

        outputFileWrite << contentOutput << std::endl;
        outputFileWrite.close();
    }
    else {
        printf("cant open file\n");
    }

    UpdateValues(optionID);

}

void Editor::EditShortcuts::WriteToShortcuts(bool ctrl, bool shift, bool alt, char character[1], int optionID) {

    std::ifstream inputFile("shortcuts.txt");
    std::string content;
    if (inputFile.is_open()) {

        //set content string to inputFile contents
        inputFile >> content;
        //std::cout << content << std::endl;

        inputFile.close();
    }
            
    //update characters
                     
    content[(optionID * 14)] = ctrl ? '1':'0';
    content[(optionID * 14)+1] = shift ? '1':'0';
    content[(optionID * 14)+2] = alt ? '1':'0';
    content[(optionID * 14) + 3] = character[0];

    //open output file
    std::ofstream outputFile("shortcuts.txt");

    if (outputFile.is_open()) {
        //add content to output file
        //outputFile << std::to_string(ctrl ? 1:0) << std::to_string(shift ? 1 : 0) << std::to_string(alt ? 1 : 0) << std::endl;
        outputFile << content << std::endl;
        outputFile.close();
    }
    else {
        printf("cant open file\n");
    }

}

void Editor::EditShortcuts::ResetAll() {

    std::ifstream readShortcutsDefault("shortcutsDefault.txt");

    std::string content;

    if (readShortcutsDefault.is_open()) {
        readShortcutsDefault >> content;
        readShortcutsDefault.close();
    }
    else {
        printf("cant open file :c");
    }

    std::ofstream writeShortcuts("shortcuts.txt");

    if (writeShortcuts.is_open()) {

        writeShortcuts << content << std::endl;
        writeShortcuts.close();
    }
    else {
        printf("cant open file\n");
    }

    UpdateValues(-1);


}

void::Editor::EditShortcuts::UpdateValues(int optionID /*set optionID to -1 to update all values*/) {

    std::ifstream readShortcuts("shortcuts.txt");

    std::string content;
    if (readShortcuts.is_open()) {
        readShortcuts >> content;
    }
    else {
        printf("cant open file >='^[");
    }

    if (optionID == -1 || optionID == 0) {
        newCtrl = (content[(14 * 0)] == '1');
        newShift = (content[(14 * 0) + 1] == '1');
        newAlt = (content[(14 * 0) + 2] == '1');
        newChar[0] = (content[(14 * 0) + 3]);
    }

    if (optionID == -1 || optionID == 1) {
        openCtrl = (content[(14 * 1)] == '1');
        openShift = (content[(14 * 1) + 1] == '1');
        openAlt = (content[(14 * 1) + 2] == '1');
        openChar[0] = (content[(14 * 1) + 3]);
    }

    if (optionID == -1 || optionID == 2) {
        saveCtrl = (content[(14 * 2)] == '1');
        saveShift = (content[(14 * 2) + 1] == '1');
        saveAlt = (content[(14 * 2) + 2] == '1');
        saveChar[0] = (content[(14 * 2) + 3]);
    }

    if (optionID == -1 || optionID == 3) {
        saveAsCtrl = (content[(14 * 3)] == '1');
        saveAsShift = (content[(14 * 3) + 1] == '1');
        saveAsAlt = (content[(14 * 3) + 2] == '1');
        saveAsChar[0] = (content[(14 * 3) + 3]);
    }

    if (optionID == -1 || optionID == 4) {
        undoCtrl = (content[(14 * 4)] == '1');
        undoShift = (content[(14 * 4) + 1] == '1');
        undoAlt = (content[(14 * 4) + 2] == '1');
        undoChar[0] = (content[(14 * 4) + 3]);
    }

    if (optionID == -1 || optionID == 5) {
        redoCtrl = (content[(14 * 5)] == '1');
        redoShift = (content[(14 * 5) + 1] == '1');
        redoAlt = (content[(14 * 5) + 2] == '1');
        redoChar[0] = (content[(14 * 5) + 3]);
    }

    if (optionID == -1 || optionID == 6) {
        selectAllCtrl = (content[(14 * 6)] == '1');
        selectAllShift = (content[(14 * 6) + 1] == '1');
        selectAllAlt = (content[(14 * 6) + 2] == '1');
        selectAllChar[0] = (content[(14 * 6) + 3]);
    }

    if (optionID == -1 || optionID == 7) {
        deselectAllCtrl = (content[(14 * 7)] == '1');
        deselectAllShift = (content[(14 * 7) + 1] == '1');
        deselectAllAlt = (content[(14 * 7) + 2] == '1');
        deselectAllChar[0] = (content[(14 * 7) + 3]);
    }

    if (optionID == -1 || optionID == 8) {
        cutCtrl = (content[(14 * 8)] == '1');
        cutShift = (content[(14 * 8) + 1] == '1');
        cutAlt = (content[(14 * 8) + 2] == '1');
        cutChar[0] = (content[(14 * 8) + 3]);
    }

    if (optionID == -1 || optionID == 9) {
        copyCtrl = (content[(14 * 9)] == '1');
        copyShift = (content[(14 * 9) + 1] == '1');
        copyAlt = (content[(14 * 9) + 2] == '1');
        copyChar[0] = (content[(14 * 9) + 3]);
    }

    if (optionID == -1 || optionID == 10) {
        pasteCtrl = (content[(14 * 10)] == '1');
        pasteShift = (content[(14 * 10) + 1] == '1');
        pasteAlt = (content[(14 * 10) + 2] == '1');
        pasteChar[0] = (content[(14 * 10) + 3]);
    }

    if (optionID == -1 || optionID == 11) {
        preferencesCtrl = (content[(14 * 11)] == '1');
        preferencesShift = (content[(14 * 11) + 1] == '1');
        preferencesAlt = (content[(14 * 11) + 2] == '1');
        preferencesChar[0] = (content[(14 * 11) + 3]);
    }

    if (optionID == -1 || optionID == 12) {
        projectSettingsCtrl = (content[(14 * 12)] == '1');
        projectSettingsShift = (content[(14 * 12) + 1] == '1');
        projectSettingsAlt = (content[(14 * 12) + 2] == '1');
        projectSettingsChar[0] = (content[(14 * 12) + 3]);
    }

    if (optionID == -1 || optionID == 13) {
        helpCtrl = (content[(14 * 13)] == '1');
        helpShift = (content[(14 * 13) + 1] == '1');
        helpAlt = (content[(14 * 13) + 2] == '1');
        helpChar[0] = (content[(14 * 13) + 3]);
    }
}