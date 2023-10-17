#include "Editor.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>

void Editor::SetupVariableInput()
{
    input = 0;
    storedInput = '0';
}

void Editor::InputVar()
{
    //code for creating a basic window
    if (ImGui::Begin("testWindow"))
    {
        ImGui::Text("Input Variable >");

        ImGui::InputTextWithHint("##inputVariable", &storedInput, &input, 8);
    }ImGui::End();

    if (input != 0)
    {
        storedInput = input;
        input = 0;
    }
    std::cout << input;
}