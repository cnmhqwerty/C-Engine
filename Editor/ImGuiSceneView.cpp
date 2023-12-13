#include "ImGuiSceneView.h"
#include <iostream>
#include "../Runtime/EngineRuntime.h"

void Editor::ImGuiSceneView::UpdateImGuiSceneView() {

    RenderImGuiSceneView();
    Runtime::EngineRuntime::GetGraphics()->UpdateWindowPos(topLeftX, topLeftY, windowWidth, windowHeight);
    
}

void Editor::ImGuiSceneView::RenderImGuiSceneView() {

    if (ImGui::Begin("Scene View"))
    {

        topLeftX = ImGui::GetWindowPos().x;
        topLeftY = ImGui::GetWindowPos().y;
        windowWidth = (int)ImGui::GetWindowWidth();
        windowHeight = (int)ImGui::GetWindowHeight();



        ImGui::End();
        


    }

}

