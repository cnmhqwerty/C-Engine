#include "Layout.h"
#include <iostream>
#include <fstream>

void Editor::Layout::DisplayLayouts() {

	//std::cout << "LAYOUT" << std::endl;
	if (ImGui::MenuItem("Layout 1")) {
		UpdateSelectedLayout("1");
	}

	if (ImGui::MenuItem("Layout 2")) {
		UpdateSelectedLayout("2");
	}

	if (ImGui::MenuItem("Layout 3")) {
		UpdateSelectedLayout("3");
	}

}

void Editor::Layout::UpdateSelectedLayout(std::string selectedLayout) {

	std::ofstream layouts("layouts.txt");

	if (layouts.is_open()) {

		layouts << selectedLayout;

	}

}