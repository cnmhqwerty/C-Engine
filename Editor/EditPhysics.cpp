#include "EditPhysics.h"
#include "PhysicsValues.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>

namespace Editor 
{
	EditPhysics::EditPhysics(PhysicsValues& values, EditVariables& inputBox, EditVariables& inputBox2)
	{
		ImGui::SetNextWindowSize(ImVec2(500,500));
		if (ImGui::Begin("Physics Window"))
		{

			ImGui::Checkbox("Box 2D", &values.Box2D);
			inputBox.InputVar();
			inputBox2.InputVar();
			ImGui::Checkbox("World Gravity", &values.WorldGravity);
		}
		ImGui::End();
	}
	EditPhysics::~EditPhysics() {};
}