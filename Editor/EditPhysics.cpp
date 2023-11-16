#include "EditPhysics.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>

namespace Editor 
{
	EditPhysics::EditPhysics()
	{
		ImGui::SetNextWindowSize(ImVec2(500,500));
		if (ImGui::Begin("Physics Window"))
		{

			if (ImGui::Button("Search"))
			{
				std::cout << "Searching for: " <<  std::endl;

			}

		}
		ImGui::End();
	}
	EditPhysics::~EditPhysics() {};
}