#pragma once
#include <string>

namespace Editor
{
    class hierarchy
    {
    public:
        hierarchy();
        virtual ~hierarchy();
    };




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
}
