#include "Docking.h"
#include <imgui.h>
#include <imgui_internal.h>

void Editor::DefaultLayout() 
{
	ImGuiID dockspace_id = ImGui::GetID("MyDockSpace");
	ImVec2 window_size = ImGui::GetWindowSize();
	ImGui::DockBuilderRemoveNode(dockspace_id); // Clear out existing layout
	ImGui::DockBuilderAddNode(dockspace_id, (1<<10)); // Add empty node ImGuiDockNodeFlagsPrivate_::ImGuiDockNodeFlags_Dockspace
	ImGui::DockBuilderSetNodeSize(dockspace_id, window_size);

	ImGuiID dock_main_id = dockspace_id; // This variable will track the document node, however we are not using it here as we aren't docking anything into it.
	ImGuiID dock_id_prop = ImGui::DockBuilderSplitNode(dock_main_id, ImGuiDir_Left, 0.20f, NULL, &dock_main_id);
	ImGuiID dock_id_bottom = ImGui::DockBuilderSplitNode(dock_main_id, ImGuiDir_Down, 0.20f, NULL, &dock_main_id);

	ImGui::DockBuilderDockWindow("Log", dock_id_bottom);
	ImGui::DockBuilderDockWindow("Properties", dock_id_prop);
	ImGui::DockBuilderDockWindow("Mesh", dock_id_prop);
	ImGui::DockBuilderDockWindow("Extra", dock_id_prop);
	ImGui::DockBuilderFinish(dockspace_id);


	
}

void Editor::Docking() 
{
	ImGui::DockSpaceOverViewport(ImGui::GetMainViewport());
}