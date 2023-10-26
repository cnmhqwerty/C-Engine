#include "imgui.h"
#include "EditShortcuts.h"
#include <iostream>
#include <fstream>
#include <string>

bool test = false;

void Editor::EditShortcuts::DisplayEditShortcuts() {

    input = 0;
    storedInput = '0';

    if (ImGui::CollapsingHeader("Keyboard Shortcuts:"))
    {
        ImGui::BulletText("Customise the keyboard shortcuts  by toggling Ctrl, Shift, Alt, and then choosing a key.");

        EditFile();
        EditEdit();
        EditAssets();
        EditSettings();
        EditView();
        EditHelp();
        EditOther();

    }

}

void Editor::EditShortcuts::EditFile() {
    ImGui::SeparatorText("File: ");
    if (ImGui::BeginTable("File", 6, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg))
    {
        ImGui::TableNextColumn(); ImGui::Text("New: ");
        ImGui::TableNextColumn(); ImGui::Checkbox("Ctrl##newCtrl", &newCtrl);
        ImGui::TableNextColumn(); ImGui::Checkbox("Shift##newShift", &newShift);
        ImGui::TableNextColumn(); ImGui::Checkbox("Alt##newAlt", &newAlt);
        ImGui::TableNextColumn(); ImGui::InputTextWithHint("##inputVariable", &newChar, &newChar, 1);
        ImGui::TableNextColumn();
        if (ImGui::Button("Save##saveNew")) {
            //printf("save new\n");
            WriteToShortcuts(newCtrl, newShift, newAlt, storedInput, 0);

        }

        ImGui::TableNextColumn(); ImGui::Text("Open: ");
        ImGui::TableNextColumn(); ImGui::Checkbox("Ctrl##openCtrl", &openCtrl);
        ImGui::TableNextColumn(); ImGui::Checkbox("Shift##openShift", &openShift);
        ImGui::TableNextColumn(); ImGui::Checkbox("Alt##openAlt", &openAlt);
        ImGui::TableNextColumn(); ImGui::InputTextWithHint("##inputVariable", &storedInput, &input, 1);
        ImGui::TableNextColumn();
        if (ImGui::Button("Save##saveOpen")) {
            printf("Save\n");
            WriteToShortcuts(openCtrl, openShift, openAlt, storedInput, 1);
        }

        ImGui::TableNextColumn(); ImGui::Text("Save: ");
        ImGui::TableNextColumn(); ImGui::Checkbox("Ctrl##saveCtrl", &saveCtrl);
        ImGui::TableNextColumn(); ImGui::Checkbox("Shift##saveShift", &saveShift);
        ImGui::TableNextColumn(); ImGui::Checkbox("Alt##saveAlt", &saveAlt);
        ImGui::TableNextColumn(); ImGui::InputTextWithHint("##inputVariable", &storedInput, &input, 1);
        ImGui::TableNextColumn();
        if (ImGui::Button("Save##saveSave")) {
            printf("Save\n");
            //WriteToShortcuts();
        }

        ImGui::TableNextColumn(); ImGui::Text("Save As: ");
        ImGui::TableNextColumn(); ImGui::Checkbox("Ctrl##saveAsCtrl", &saveAsCtrl);
        ImGui::TableNextColumn(); ImGui::Checkbox("Shift##saveAsShift", &saveAsShift);
        ImGui::TableNextColumn(); ImGui::Checkbox("Alt##saveAsAlt", &saveAsAlt);
        ImGui::TableNextColumn(); ImGui::InputTextWithHint("##inputVariable", &storedInput, &input, 1);
        ImGui::TableNextColumn();
        if (ImGui::Button("Save##saveSaveAs")) {
            printf("Save\n");
        }


        ImGui::EndTable();
    }
}

void Editor::EditShortcuts::EditEdit() {
    ImGui::SeparatorText("Edit: ");
    if (ImGui::BeginTable("Edit", 6, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg))
    {
        ImGui::TableNextColumn(); ImGui::Text("Undo: ");
        ImGui::TableNextColumn(); ImGui::Checkbox("Ctrl", &test);
        ImGui::TableNextColumn(); ImGui::Checkbox("Shift", &test);
        ImGui::TableNextColumn(); ImGui::Checkbox("Alt", &test);
        ImGui::TableNextColumn(); ImGui::InputTextWithHint("##inputVariable", &storedInput, &input, 1);
        ImGui::TableNextColumn();
        if (ImGui::Button("Save")) {
            printf("Save\n");
        }

        ImGui::TableNextColumn(); ImGui::Text("Redo: ");
        ImGui::TableNextColumn(); ImGui::Checkbox("Ctrl", &test);
        ImGui::TableNextColumn(); ImGui::Checkbox("Shift", &test);
        ImGui::TableNextColumn(); ImGui::Checkbox("Alt", &test);
        ImGui::TableNextColumn(); ImGui::InputTextWithHint("##inputVariable", &storedInput, &input, 1);
        ImGui::TableNextColumn();
        if (ImGui::Button("Save")) {
            printf("Save\n");
        }

        ImGui::TableNextColumn(); ImGui::Text("Select All: ");
        ImGui::TableNextColumn(); ImGui::Checkbox("Ctrl", &test);
        ImGui::TableNextColumn(); ImGui::Checkbox("Shift", &test);
        ImGui::TableNextColumn(); ImGui::Checkbox("Alt", &test);
        ImGui::TableNextColumn(); ImGui::InputTextWithHint("##inputVariable", &storedInput, &input, 1);
        ImGui::TableNextColumn();
        if (ImGui::Button("Save")) {
            printf("Save\n");
        }

        ImGui::TableNextColumn(); ImGui::Text("Deselect All: ");
        ImGui::TableNextColumn(); ImGui::Checkbox("Ctrl", &test);
        ImGui::TableNextColumn(); ImGui::Checkbox("Shift", &test);
        ImGui::TableNextColumn(); ImGui::Checkbox("Alt", &test);
        ImGui::TableNextColumn(); ImGui::InputTextWithHint("##inputVariable", &storedInput, &input, 1);
        ImGui::TableNextColumn();
        if (ImGui::Button("Save")) {
            printf("Save\n");
        }

        ImGui::TableNextColumn(); ImGui::Text("Cut: ");
        ImGui::TableNextColumn(); ImGui::Checkbox("Ctrl", &test);
        ImGui::TableNextColumn(); ImGui::Checkbox("Shift", &test);
        ImGui::TableNextColumn(); ImGui::Checkbox("Alt", &test);
        ImGui::TableNextColumn(); ImGui::InputTextWithHint("##inputVariable", &storedInput, &input, 1);
        ImGui::TableNextColumn();
        if (ImGui::Button("Save")) {
            printf("Save\n");
        }

        ImGui::TableNextColumn(); ImGui::Text("Copy: ");
        ImGui::TableNextColumn(); ImGui::Checkbox("Ctrl", &test);
        ImGui::TableNextColumn(); ImGui::Checkbox("Shift", &test);
        ImGui::TableNextColumn(); ImGui::Checkbox("Alt", &test);
        ImGui::TableNextColumn(); ImGui::InputTextWithHint("##inputVariable", &storedInput, &input, 1);
        ImGui::TableNextColumn();
        if (ImGui::Button("Save")) {
            printf("Save\n");
        }

        ImGui::TableNextColumn(); ImGui::Text("Paste: ");
        ImGui::TableNextColumn(); ImGui::Checkbox("Ctrl", &test);
        ImGui::TableNextColumn(); ImGui::Checkbox("Shift", &test);
        ImGui::TableNextColumn(); ImGui::Checkbox("Alt", &test);
        ImGui::TableNextColumn(); ImGui::InputTextWithHint("##inputVariable", &storedInput, &input, 1);
        ImGui::TableNextColumn();
        if (ImGui::Button("Save")) {
            printf("Save\n");
        }


        ImGui::EndTable();
    }
}

void Editor::EditShortcuts::EditAssets() {
}

void Editor::EditShortcuts::EditSettings() {
}

void Editor::EditShortcuts::EditView() {
}

void Editor::EditShortcuts::EditHelp() {
}

void Editor::EditShortcuts::EditOther() {
}

void Editor::EditShortcuts::WriteToShortcuts(bool ctrl, bool shift, bool alt, char character, int optionID) {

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
            content[(optionID * 14) + 3] = 'n';
            
            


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

