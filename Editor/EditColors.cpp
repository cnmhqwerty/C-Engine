#include "EditColors.h"
#include <fstream>
#include <iostream>
#include <string>

static ImGuiTableFlags flags = ImGuiTableFlags_Borders | ImGuiTableFlags_Resizable | ImGuiTableFlags_ContextMenuInBody | ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_NoHostExtendX;
static ImVec4 barColor = ImVec4(28.0f / 255.0f, 67.0f / 255.0f, 137.0f / 255.0f, 255.0f / 255.0f);
static ImVec4 windowBgColor = ImVec4(28.0f / 255.0f, 67.0f / 255.0f, 137.0f / 255.0f, 255.0f / 255.0f);
static ImVec4 textColor = ImVec4(28.0f / 255.0f, 67.0f / 255.0f, 137.0f / 255.0f, 255.0f / 255.0f);
static ImVec4 buttonHoverColor = ImVec4(28.0f / 255.0f, 67.0f / 255.0f, 137.0f / 255.0f, 255.0f / 255.0f);
static ImVec4 buttonHoverColor2 = ImVec4(28.0f / 255.0f, 67.0f / 255.0f, 137.0f / 255.0f, 255.0f / 255.0f);
static ImVec4 buttonActiveColor = ImVec4(28.0f / 255.0f, 67.0f / 255.0f, 137.0f / 255.0f, 255.0f / 255.0f);
static ImVec4 color3 = ImVec4(28.0f / 255.0f, 67.0f / 255.0f, 137.0f / 255.0f, 255.0f / 255.0f);
static bool ref_color = false;
static ImVec4 ref_color_v(1.0f, 0.0f, 1.0f, 0.5f);


void Editor::EditColors::DisplayEditColors() {
    UpdateAutomaticColors();

    ImGuiIO& io = ImGui::GetIO();
    if (io.KeyCtrl) {
        SyncColors(0);
        SyncColors(1);
        SyncColors(2);

    }

    static bool alpha_preview = true;
    static bool alpha_half_preview = false;
    static bool drag_and_drop = true;
    static bool options_menu = true;
    static bool hdr = false;
    static ImVec4 color_hsv(0.23f, 1.0f, 1.0f, 1.0f); // Stored as HSV!

    ImGuiColorEditFlags misc_flags = (hdr ? ImGuiColorEditFlags_HDR : 0) | (drag_and_drop ? 0 : ImGuiColorEditFlags_NoDragDrop) | (alpha_half_preview ? ImGuiColorEditFlags_AlphaPreviewHalf : (alpha_preview ? ImGuiColorEditFlags_AlphaPreview : 0)) | (options_menu ? 0 : ImGuiColorEditFlags_NoOptions);
    //ImGuiColorEditFlags_DisplayRGB | ImGuiColorEditFlags_InputHSV | ImGuiColorEditFlags_Float
    ImGuiColorEditFlags flags = misc_flags;
    flags |= ImGuiColorEditFlags_AlphaBar;
    //flags |= ImGuiColorEditFlags_PickerHueBar;
    flags |= ImGuiColorEditFlags_DisplayHex;
    flags |= ImGuiColorEditFlags_PickerHueWheel;

    float w = (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.y) * 0.16f;

    ImGui::SetNextItemWidth(w);
    ImGui::ColorPicker4("Window Bar Colour", (float*)&barColor, flags, ref_color ? &ref_color_v.x : NULL);
    ImGui::SameLine();
    if (ImGui::Button("Save##saveColor000")) {
        WriteToColors(0, barColor);
    }
    ImGui::SameLine();
    if (ImGui::Button("ResetTo Default##resetColor000")) {
        ResetDefaultColors(0);
        SyncColors(0);
    }

    ImGui::SetNextItemWidth(w);
    ImGui::ColorPicker4("Window Background Colour", (float*)&windowBgColor, flags, ref_color ? &ref_color_v.x : NULL);
    ImGui::SameLine();
    if (ImGui::Button("Save##saveColor001")) {
        WriteToColors(1, windowBgColor);
    }
    ImGui::SameLine();
    if (ImGui::Button("Reset To Default##resetColor001")) {
        ResetDefaultColors(1);
        SyncColors(1);
    }

    ImGui::SetNextItemWidth(w);
    ImGui::ColorPicker4("Text Colour", (float*)&textColor, flags, ref_color ? &ref_color_v.x : NULL);
    ImGui::SameLine();
    if (ImGui::Button("Save##saveColor002")) {
        WriteToColors(2, textColor);
    }
    ImGui::SameLine();
    if (ImGui::Button("Reset To Default##resetColor002")) {
        ResetDefaultColors(2);
        SyncColors(2);
    }

}


void Editor::EditColors::WriteToColors(int optionID, ImVec4 updatedColor) {
    std::ifstream inputFile("colors.txt");
    std::string updatedColorContent;
    std::string content;

    if (inputFile.is_open()) {

        inputFile >> content;
        inputFile.close();

    }

    updatedColorContent = std::to_string(updatedColor.x) + std::to_string(updatedColor.y) + std::to_string(updatedColor.z) + std::to_string(updatedColor.w);
    std::cout << updatedColorContent + "hi" << std::endl;

    int start = optionID * 42;
    if (content.length() < start + 32) {
        content.resize(start + 32, ' ');  // Resize and fill with spaces if necessary
    }

    for (int i = 0; i < 32; i++) {
        if (i < updatedColorContent.length()) {
            content[start + i] = updatedColorContent[i];
        }
        else {
            break;
        }
    }


    std::cout << "Content: " + content << std::endl;

    std::ofstream outputFile("colors.txt");
    if (outputFile.is_open()) {

        outputFile << content << std::endl;
        outputFile.close();

    }

}

void Editor::EditColors::UpdateAutomaticColors() {

    //BUTTON HOVER COLOR
    if (barColor.x >= 0.5f) {
        buttonHoverColor.x = (barColor.x - 0.2f);
    }
    else {
        buttonHoverColor.x = (barColor.x + 0.2f);
    }

    if (barColor.y >= 0.5f) {
        buttonHoverColor.y = (barColor.y - 0.2f);
    }
    else {
        buttonHoverColor.y = (barColor.y + 0.2f);
    }

    if (barColor.z >= 0.5f) {
        buttonHoverColor.z = (barColor.z - 0.2f);
    }
    else {
        buttonHoverColor.z = (barColor.z + 0.2f);
    }
    buttonHoverColor.w = (1.0f);

    //BUTTON HOVER COLOR 2
    if (barColor.x >= 0.5f) {
        buttonHoverColor2.x = (barColor.x - 0.25f);
    }
    else {
        buttonHoverColor2.x = (barColor.x + 0.25f);
    }

    if (barColor.y >= 0.5f) {
        buttonHoverColor2.y = (barColor.y - 0.25f);
    }
    else {
        buttonHoverColor2.y = (barColor.y + 0.25f);
    }

    if (barColor.z >= 0.5f) {
        buttonHoverColor2.z = (barColor.z - 0.25f);
    }
    else {
        buttonHoverColor2.z = (barColor.z + 0.25f);
    }
    buttonHoverColor.w = (1.0f);


    //BUTTON ACTIVE COLOR
    if (barColor.x >= 0.5f) {
        buttonActiveColor.x = (barColor.x - 0.3f);
    }
    else {
        buttonActiveColor.x = (barColor.x + 0.3f);
    }

    if (barColor.y >= 0.5f) {
        buttonActiveColor.y = (barColor.y - 0.3f);
    }
    else {
        buttonActiveColor.y = (barColor.y + 0.3f);
    }

    if (barColor.z >= 0.5f) {
        buttonActiveColor.z = (barColor.z - 0.3f);
    }
    else {
        buttonActiveColor.z = (barColor.z + 0.3f);
    }
    buttonActiveColor.w = (1.0f);

    //BAR COLOR BACKGROUND
    if (barColor.x >= 0.5f) {
        barColorBackground.x = (barColor.x - 0.1f);
    }
    else {
        barColorBackground.x = (barColor.x + 0.1f);
    }

    if (barColor.y >= 0.5f) {
        barColorBackground.y = (barColor.y - 0.1f);
    }
    else {
        barColorBackground.y = (barColor.y + 0.1f);
    }

    if (barColor.z >= 0.5f) {
        barColorBackground.z = (barColor.z - 0.1f);
    }
    else {
        barColorBackground.z = (barColor.z + 0.1f);
    }

    barColorBackground.w = (1.0f);
}


void Editor::EditColors::SyncColors(int optionID) {
    std::ifstream inputFile("colors.txt");
    std::string contentFull;
    inputFile >> contentFull;

    if (inputFile.is_open()) {

        if (contentFull.length() >= (optionID * 8) + 8) {
            std::string contentR = contentFull.substr(optionID * 42, 8); //ASSIGN FIRST 8 CHARACTERS
            std::string contentG = contentFull.substr(optionID * 42 + 8, 8);
            std::string contentB = contentFull.substr(optionID * 42 + 16, 8);
            std::string contentA = contentFull.substr(optionID * 42 + 24, 8);

            //std::cout << "CONTENT RED: " + contentR << std::endl;
            //std::cout << "CONTENT GREEN: " + contentG << std::endl;
            //std::cout << "CONTENT BLUE: " + contentB << std::endl;
            //std::cout << "CONTENT ALPHA: " + contentA << std::endl;
            //std::cout << "" << std::endl;

            switch (optionID) {
            case 0:
                barColor.x = std::stof(contentR);
                barColor.y = std::stof(contentG);
                barColor.z = std::stof(contentB);
                barColor.w = std::stof(contentA);
                break;

            case 1:
                windowBgColor.x = std::stof(contentR);
                windowBgColor.y = std::stof(contentG);
                windowBgColor.z = std::stof(contentB);
                windowBgColor.w = std::stof(contentA);
                break;

            case 2:
                textColor.x = std::stof(contentR);
                textColor.y = std::stof(contentG);
                textColor.z = std::stof(contentB);
                textColor.w = std::stof(contentA);
                break;

            }
        }
    } else {
    }
}

void Editor::EditColors::ResetDefaultColors(int optionID) {

    std::ifstream inputFile("colorsDefault.txt");
    std::string defaultContent;
    std::string defaultContentFull;
    if (inputFile.is_open()) {
        
        inputFile >> defaultContentFull;
        defaultContent = defaultContentFull.substr(optionID * 42, 32);

    }

    std::ifstream readOutputFile("colors.txt");
    std::string colorsContentFull;
    if (readOutputFile.is_open()) {
        readOutputFile >> colorsContentFull;
    }

    std::ofstream outputFile("colors.txt");
    if (outputFile.is_open()) {

        for (int i = 0; i < 32; i++) {
            int start = optionID * 42;
            colorsContentFull[start + i] = defaultContent[i];
        }
        outputFile << colorsContentFull;
    }
    SyncColors(optionID);
}

void Editor::EditColors::PushInitialColors() {

    ImGui::PushStyleColor(ImGuiCol_Header, barColorBackground);
    ImGui::PushStyleColor(ImGuiCol_WindowBg, windowBgColor);
    ImGui::PushStyleColor(ImGuiCol_Text, textColor);
    ImGui::PushStyleColor(ImGuiCol_Button, barColor);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, buttonHoverColor);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, buttonActiveColor);
    ImGui::PushStyleColor(ImGuiCol_MenuBarBg, barColor);
    ImGui::PushStyleColor(ImGuiCol_Header, barColor);
    ImGui::PushStyleColor(ImGuiCol_ScrollbarBg, barColorBackground);
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab, barColor);
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabHovered, buttonHoverColor);
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabActive, buttonActiveColor);
    ImGui::PushStyleColor(ImGuiCol_TitleBg, barColor);
    ImGui::PushStyleColor(ImGuiCol_TitleBgActive, barColorBackground);
    ImGui::PushStyleColor(ImGuiCol_Tab, barColor);
    ImGui::PushStyleColor(ImGuiCol_TabActive, buttonActiveColor);
    ImGui::PushStyleColor(ImGuiCol_TabHovered, buttonHoverColor);
    ImGui::PushStyleColor(ImGuiCol_TabUnfocused, barColorBackground);
    ImGui::PushStyleColor(ImGuiCol_TabUnfocusedActive, barColorBackground);
    ImGui::PushStyleColor(ImGuiCol_HeaderActive, buttonActiveColor);
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, buttonHoverColor);
    ImGui::PushStyleColor(ImGuiCol_SliderGrab, buttonHoverColor);
    ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, buttonActiveColor);
    ImGui::PushStyleColor(ImGuiCol_FrameBg, barColor);
    ImGui::PushStyleColor(ImGuiCol_FrameBgActive, buttonHoverColor);
    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, buttonActiveColor);
    ImGui::PushStyleColor(ImGuiCol_CheckMark, buttonHoverColor);

}