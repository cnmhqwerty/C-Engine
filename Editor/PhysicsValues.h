#pragma once
namespace Editor
{
    class PhysicsValues
    {
    public:
        PhysicsValues();
        virtual ~PhysicsValues();

        bool Box2D;
        int  Width;
        int Height;
        bool WorldGravity;
    };
}