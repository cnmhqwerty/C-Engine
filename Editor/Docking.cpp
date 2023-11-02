#include "Docking.h"
#include <imgui.h>

void Editor::Docking() 
{
	ImGui::DockSpaceOverViewport(ImGui::GetMainViewport());
}