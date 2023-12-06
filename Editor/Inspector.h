#pragma once
#include "Editor.h"

#include "Stack.h"
#include "Commands.h"

//#include "EditFloatVar.h"
#include "EditVariables.h"
#include "EditSliders.h"
#include "EditCheckboxes.h"
//#include <imgui_internal.h>

#include <string>
#include <vector>
#include <limits>
#include <EditorUtil.h>

namespace Editor
{
    class Inspector
    {
        Stack* undoStack;
        Stack* redoStack;

        float tXStore = 0;
        float tYStore = 0;

        ImGuiViewport* viewport;

    public:
        Inspector() : undoStack(nullptr), redoStack(nullptr) {};
        Inspector(Stack* undo, Stack* redo) : undoStack(undo), redoStack(redo) {};
        void RunInspector();
        //virtual ~Inspector();
        //static void UpdateSelection();
        void RunInspector(EditorUtil& values);
    };
}