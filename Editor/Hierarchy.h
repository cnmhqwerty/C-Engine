#pragma once
#include <string>
#include "imgui.h"
#include "../Runtime/Component.h"
#include "../Runtime/EngineRuntime.h"
#include <vector>

namespace Editor
{
    class Hierarchy
    {
    public:
        static Runtime::GameObject* node_clicked;

        void runHierarchy();
        virtual ~Hierarchy();
        bool saveMenuOpen = false, RenameOpen = false;
        void open();
        void AddToHierarchy(std::string name);
        void LoadIntoHierarchy(int n, Runtime::GameObject* obj, ImGuiTreeNodeFlags base_flags, string* markedForRemoval);
    };

}
