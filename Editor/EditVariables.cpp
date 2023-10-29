#include "EditVariables.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>

using namespace Editor;

void EditVariables::SetupVariableInput()
{
    //input = "";
    //storedInput = "0";

    input = 5;
    storedInput = '0';
}

void EditVariables::InputVar()
{
    //code for creating a basic window
    if (ImGui::Begin("testWindow"))
    {
        ImGui::Text("Input Variable >");

        ImGui::InputTextWithHint("##inputVariable", &storedInput, &input, 8);

        //ImGui::InputTextWithHint("##inputVariable", &(storedInput.c_str()), &(input.c_str()), 8);
        //storedInput
    }ImGui::End();

    /*if (input != "")
    {
        storedInput = input;
        input = nullptr;
    }*/

    if (input != 0)
    {
        storedInput = input;
        input = 0;
    }

    std::cout << input;
}