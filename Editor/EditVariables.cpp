#include "EditVariables.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>

using namespace Editor;

/*void EditVariables::SetupVariableInput()
{
    //input = "";
    //storedInput = "0";
    input = 5;
    storedInput = '0';
}*/

void EditVariables::InputVar()
{
    ImGui::Text(labName.c_str());

    ImGui::InputTextWithHint("##inputVariable", storedInput, input, 8);

    if (input[0] != 0)
    {
        strcpy_s(storedInput, input);
        input[0] = 0;
    }
}