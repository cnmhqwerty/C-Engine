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

//change so initialiser takes type and sets as that type. atoi() converts from string to int, atof
void EditVariables::InputVar()
{
    ImGui::Text(labName.c_str());

    ImGui::InputTextWithHint("##inputVariable", storedInput, input, 8);

    if (input[0] != 0&&ImGui::IsWindowFocused()&&ImGui::IsKeyPressed(ImGuiKey_Enter))
    {
        undoStack->Add(new InputCommand(storedInput, input));
        strcpy_s(storedInput, input);
        input[0] = 0;
    }
}

