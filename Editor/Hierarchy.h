#pragma once
#include <string>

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
    };

}
