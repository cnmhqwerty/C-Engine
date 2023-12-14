#pragma once
#include "imgui.h"
#include <iostream>
#include <string>

namespace Editor {

	class Layout {

	public:
		void DisplayLayouts();
		
	private:
		void UpdateSelectedLayout(std::string selectedLayout);

	};

}
