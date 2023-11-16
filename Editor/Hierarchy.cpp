#include "stdafx.h"
#include "Editor.h"
#include "Hierarchy.h"

#include "../Runtime/HierachyManager.h"
#include "../Runtime/GameObject.h"
#include "../Runtime/FileManager.h"


#include <vector>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include <fstream>
#include <windows.h>
#include <commdlg.h>

namespace Editor {
	//std::vector<Runtime::GameObject*> objects;
	Runtime::HierachyManager objectManager = Runtime::HierachyManager();
	/*std::vector<hierarchy_objects> objects;
	std::vector<hierarchy_objects> tempObjects;*/

	void Hierarchy::runHierarchy()
	{
		if (ImGui::Begin("Hierarchy"))
		{
			ImGui::SeparatorText("Tools");
			if (ImGui::Button("Add Object")) {
				objectManager.AddObject();
			}
			ImGui::SeparatorText("Objects");
			static int selected = -1;
			static ImGuiTreeNodeFlags base_flags = ImGuiTreeNodeFlags_OpenOnDoubleClick;
			//objects = objectManager.objects;

			auto markedForRemoval = objectManager.GetObjects().end();

			for (unsigned int n = 0; n < objectManager.GetObjects().size(); n++)
			{
				LoadIntoHierarchy(n, objectManager.GetObjects()[n], base_flags, &markedForRemoval);
			}
			// Maya needs to fix this - crashes when object list empty
			if (markedForRemoval != objectManager.GetObjects().end())
				objectManager.RemoveObject((*markedForRemoval)->name);//objects removed from temp for looping, set objects to match these removed

		}
		ImGui::End();
	}

	Hierarchy::~Hierarchy()
	{
	}

	void Hierarchy::AddToHierarchy(std::string name) {
		//objects.emplace_back(name);
		objectManager.AddObject(name);
	}

	void Hierarchy::LoadIntoHierarchy(int n, Runtime::GameObject* obj, ImGuiTreeNodeFlags base_flags, std::vector<Runtime::GameObject*>::const_iterator* markedForRemoval) {
		static int selection_mask = (1 << 2);
		Runtime::GameObject* node_clicked;
		bool hasChildren = !obj->children.empty();
		// Disable the default "open on single-click behavior" + set Selected flag according to our selection.
		// To alter selection we use IsItemClicked() && !IsItemToggledOpen(), so clicking on an arrow doesn't alter selection.
		ImGuiTreeNodeFlags node_flags = base_flags;

		//If there are children, load a tree node
		if (hasChildren) {
			const bool is_selected = (selection_mask & (1 << n) != 0);
			if (is_selected)
				node_flags |= ImGuiTreeNodeFlags_Selected;//allows for right click popup box
			bool node_open = ImGui::TreeNodeEx((void*)(intptr_t)n, node_flags, obj->name.c_str(), n);//actually adds the node

			if (ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen()) {
				node_clicked = obj; //opens node
				cout << node_clicked->name.c_str() << endl;
			}

			if (ImGui::BeginPopupContextItem()) // <-- use last item id as popup id
			{
				ImGui::Text("This a popup for \"%s\"!", obj->name.c_str());

				//if (ImGui::Button("Remove Object"))
					//markedForRemoval = objectManager.GetObjects().begin() + n;

				if (ImGui::Button("Add New Child"))
					obj->SetChild(new Runtime::GameObject(&objectManager));

				ImGui::EndPopup();
			}
			ImGui::SetItemTooltip("Right-click to open popup menu");//right click opens popup


			if (node_open) //here loads child variables if there are any
			{
				auto markedForRemoval = obj->children.end();

				for (unsigned int i = 0; i < obj->children.size(); i++)
				{
					LoadIntoHierarchy(i, obj->children[i], base_flags, &markedForRemoval);
					//cout << obj->children[i]->name.c_str() << endl;
				}

				ImGui::TreePop();
			}
		}

		//if there are no children load a leaf node
		else {
			node_flags |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen; // ImGuiTreeNodeFlags_Bullet
			const bool is_selected = (selection_mask & (1 << n) != 0);
			if (is_selected)
				node_flags |= ImGuiTreeNodeFlags_Selected; //allows for right click popup box
			bool node_open = ImGui::TreeNodeEx((void*)(intptr_t)n, node_flags, obj->name.c_str(), n);


			if (ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen()) {
				node_clicked = obj; //opens node
				cout << node_clicked->name.c_str() << endl;
			}


			if (ImGui::BeginPopupContextItem()) // <-- use last item id as popup id
			{
				ImGui::Text("This a popup for \"%s\"!", obj->name.c_str());

				if (ImGui::Button("Remove Object")) {
					*markedForRemoval = objectManager.GetObjects().begin() + n;
					//markedForRemoval = &(objectManager.GetObjects().begin() + n);
				}

				if (ImGui::Button("Add New Child")) {
					obj->SetChild(new Runtime::GameObject(&objectManager));
				}

				ImGui::EndPopup();
			}
			ImGui::SetItemTooltip("Right-click to open popup menu");//right click opens popup
		}
	}
	
	std::wstring getOpenFileName() {
		OPENFILENAMEW ofn;
		wchar_t szFileName[MAX_PATH] = { 0 };

		ZeroMemory(&ofn, sizeof(ofn));
		ofn.lStructSize = sizeof(ofn);
		ofn.hwndOwner = NULL; // If you have a window, set its handle here
		ofn.lpstrFilter = __TEXT("All\0*.*\0Text\0*.TXT\0");
		ofn.lpstrFile = szFileName;
		ofn.nMaxFile = sizeof(szFileName) / sizeof(*szFileName);
		ofn.lpstrTitle = L"Select a File";
		ofn.Flags = OFN_DONTADDTORECENT | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;

		if (GetOpenFileNameW(&ofn) == TRUE) {
			// The selected file name is in szFileName as a wstring
			return std::wstring(szFileName);
		}

		// Return an empty string if no file is selected
		return L"";
	}

	void Hierarchy::save() {

		/*std::ofstream outputFile("objects.txt");
		std::string contentOut;

		//update characters
		for (unsigned int n = 0; n < objectManager.GetObjects().size(); n++)
		{
			contentOut += objectManager.GetObjects()[n]->name.c_str(); //writes name
			contentOut += ','; //adds , as delimiter
		}

		std::cout << contentOut << std::endl;

		if (outputFile.is_open()) { //checks and opens if not open
			outputFile << contentOut; //writes out to the file
			outputFile.close();
		}*/
		Runtime::FileManager::Serialise(objectManager, "objects.txt");
	}

	void Hierarchy::open() {
		/*std::ifstream inputFile("objects.txt");
		std::string contentIn;

		if (inputFile.is_open()) {
			objectManager = Runtime::HierachyManager(); //empties current hierarchy
			inputFile >> contentIn;
			std::string delimiter = ",";
			size_t pos = 0;
			std::string token;
			while ((pos = contentIn.find(delimiter)) != std::string::npos) { // loops file contents, separating by delimiter
				token = contentIn.substr(0, pos);
				std::cout << token << std::endl;
				contentIn.erase(0, pos + delimiter.length());
				std::cout << contentIn << std::endl;
				//objectManager.AddObject(token);
				AddToHierarchy(token); //adds each object from file back to hierarchy
			}
			if (contentIn.length() > 0) { objectManager.AddObject(contentIn); AddToHierarchy(contentIn); }//adds last from file if it isnt empty
			inputFile.close();
		}*/
		std::wstring str = getOpenFileName();
		wprintf(str.c_str());
		objectManager = Runtime::FileManager::Deserialise(str);
	}
}