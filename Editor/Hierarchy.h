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
        const char* name;
        hierarchy_objects()
        {
            name = "empty";
        }
        hierarchy_objects(const char* Name)
        {
            name = Name;
        }
        virtual ~hierarchy_objects();
    };
}
