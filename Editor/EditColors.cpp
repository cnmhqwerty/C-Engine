#include "EditColors.h"

static ImGuiTableFlags flags = ImGuiTableFlags_Borders | ImGuiTableFlags_Resizable | ImGuiTableFlags_ContextMenuInBody | ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_NoHostExtendX;
static ImVec4 barColor = ImVec4(28.0f / 255.0f, 67.0f / 255.0f, 137.0f / 255.0f, 255.0f / 255.0f);
static ImVec4 windowBgColor = ImVec4(28.0f / 255.0f, 67.0f / 255.0f, 137.0f / 255.0f, 255.0f / 255.0f);
static bool ref_color = false;
static ImVec4 ref_color_v(1.0f, 0.0f, 1.0f, 0.5f);

void Editor::EditColors::DisplayEditColors() {

    if (ImGui::CollapsingHeader("COLOURS 1")) {
    }
    if (ImGui::CollapsingHeader("COLOURS 2")) {
    }


    static bool alpha_preview = true;
    static bool alpha_half_preview = false;
    static bool drag_and_drop = true;
    static bool options_menu = true;
    static bool hdr = false;

    ImGuiColorEditFlags misc_flags = (hdr ? ImGuiColorEditFlags_HDR : 0) | (drag_and_drop ? 0 : ImGuiColorEditFlags_NoDragDrop) | (alpha_half_preview ? ImGuiColorEditFlags_AlphaPreviewHalf : (alpha_preview ? ImGuiColorEditFlags_AlphaPreview : 0)) | (options_menu ? 0 : ImGuiColorEditFlags_NoOptions);

    ImGuiColorEditFlags flags = misc_flags;
    flags |= ImGuiColorEditFlags_AlphaBar;
    flags |= ImGuiColorEditFlags_PickerHueBar;
    flags |= ImGuiColorEditFlags_DisplayHex;
    ImGui::ColorPicker4("Window Bar Colour", (float*)&barColor, flags, ref_color ? &ref_color_v.x : NULL);
    ImGui::ColorPicker4("Window Background Colour", (float*)&windowBgColor, flags, ref_color ? &ref_color_v.x : NULL);

}