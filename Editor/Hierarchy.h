#pragma once
#include <string>
#include "imgui.h"
#include "../Runtime/Component.h"
#include <vector>

namespace Editor
{

    class hierarchy_objects
    {
    public:
        std::string name;
        hierarchy_objects()
        {
            name = "empty";
        }
        hierarchy_objects(std::string Name)
        {
            name = Name;
        }
    };

    class Hierarchy
    {
    public:
        void runHierarchy();
        virtual ~Hierarchy();
        void save();
        void open();
        void AddToHierarchy(std::string name);
        void LoadIntoHierarchy(int n, Runtime::GameObject* obj, ImGuiTreeNodeFlags base_flags, std::vector<Runtime::GameObject*>::const_iterator* markedForRemoval);
    };

}
