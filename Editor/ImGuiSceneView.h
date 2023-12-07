#pragma once
#include "imgui.h"

namespace Editor {

	class ImGuiSceneView {

	public:
		void UpdateImGuiSceneView();

		int topLeftY = 0;
		int topLeftX = 0;

		int windowWidth;
		int windowHeight;

	private:
		void RenderImGuiSceneView();

	};

}