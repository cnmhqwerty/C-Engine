#include "PhysicsValues.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"


Editor::PhysicsValues::PhysicsValues()
{
    Box2D = false;
    Width = 0;
    Height = 0;
    WorldGravity = false;

}

Editor::PhysicsValues::~PhysicsValues()
{
}