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
#include "EditCheckboxes.h"

namespace Editor
{
    class Inspector
    {
        Stack* undoStack;
        Stack* redoStack;
        bool storeSlider1;

        //POSITION COMPONENT
        float tXStore = 0;
        float tYStore = 0;

        //SCALE COMPONENT
        float tXScale = 1;
        float tYScale = 1;

        //ROTATION COMPONENT
        float tRot = 0;

        //BOX2D COMPONENT
        float tBoxWidth = 0;
        float tBoxHeight = 0;

        bool tDynamicCheck = false;

        //SPRITE RENDERER COMPONENT
        float tSWidth = 0;
        float tSHeight = 0;

        //UITEXT COMPONENT
        const static int MAX_SIZE = 999;

        char UITextInput[MAX_SIZE];
        char UITextStoredInput[MAX_SIZE];

        string UITextInputStr = "";

        int UITextSize = 15;

        int UITextFont = 1;

        //AUDIO COMPONENT
        int tVol = 100;

        //EFFECT COMPONENT
        int tDelay = 0;

        //TAGS
        char tTag[MAX_SIZE];

        //ImGuiViewport* viewport;

    public:
        Inspector() : undoStack(nullptr), redoStack(nullptr) {};
        Inspector(Stack* undo, Stack* redo) : undoStack(undo), redoStack(redo) {
        };
        void RunInspector();
        //virtual ~Inspector();
        //static void UpdateSelection();
        void RunInspector(EditorUtil& values);
    };
}