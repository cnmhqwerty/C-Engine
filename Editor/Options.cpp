#include "Options.h"
#include <iostream>
#include "imgui.h"
#include "GameLoop.h"

void Editor::Options::RenderOptions() {

    if (ImGui::Begin("Options"))
    {

        ImGui::Checkbox("Dock Scene View", &dockSceneView);
        if (dockSceneView) {
            std::cout << "TRUE!!!" << std::endl;

        }
        else {
            std::cout << "false" << std::endl;
        }

        Runtime::EngineRuntime::GetGraphics()->SetDockSceneView(dockSceneView);

        ImGui::End();



    }

}

