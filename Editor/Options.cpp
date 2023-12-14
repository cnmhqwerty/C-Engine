#include "Options.h"
#include <iostream>
#include "imgui.h"
#include "../Runtime/EngineRuntime.h"

void Editor::Options::RenderOptions() {

    if (ImGui::Begin("Options"))
    {

        //ImGui::Checkbox("Dock Scene View (broke)", &dockSceneView);

        Runtime::EngineRuntime::GetGraphics()->SetDockSceneView(dockSceneView);

        ImGui::End();



    }

}

