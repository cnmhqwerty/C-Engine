#include "stdafx.h"
#include "Editor.h"
#include "Hierarchy.h"

#include "../Runtime/HierachyManager.h"
#include "../Runtime/GameObject.h"
#include "../Runtime/Serializer.h"

#include <vector>
#include "imgui.h"
#include "imgui_stdlib.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include <fstream>
#include <windows.h>
#include <commdlg.h>

namespace Editor {
	//std::vector<Runtime::GameObject*> objects;
	//Runtime::HierachyManager objectManager = Runtime::HierachyManager();
	
	//Runtime::HierachyManager objectManager = Runtime::HierachyManager();
	/*std::vector<hierarchy_objects> objects;
	std::vector<hierarchy_objects> tempObjects;*/

	Runtime::GameObject* Hierarchy::node_clicked;
	Runtime::GameObject* tempObj;

	void Hierarchy::runHierarchy()
	{

		if (ImGui::Begin("Hierarchy"))
		{
			ImGui::SeparatorText("Tools");
			if (ImGui::Button("Add Object")) {
				Runtime::EngineRuntime::GetHierarchy()->AddObject();
			}
			ImGui::SeparatorText("Objects");
			static int selected = -1;
			static ImGuiTreeNodeFlags base_flags = ImGuiTreeNodeFlags_OpenOnDoubleClick;
			//objects = objectManager.objects;

			string markedForRemoval = "";//objectManager.GetObjects().end();

			for (unsigned int n = 0; n < Runtime::EngineRuntime::GetHierarchy()->GetObjects().size(); n++)
			{
				LoadIntoHierarchy(n, Runtime::EngineRuntime::GetHierarchy()->GetObjects()[n], base_flags, &markedForRemoval);
			}
			// Maya needs to fix this - crashes when object list empty
			if (markedForRemoval != "")//objectManager.GetObjects().end())
				Runtime::EngineRuntime::GetHierarchy()->RemoveObject(markedForRemoval);//objects removed from temp for looping, set objects to match these removed

			if (saveMenuOpen) {
				ImGui::OpenPopup("Save As"); //imgui ID problems means this has to be done using a bool for some reason idk
				saveMenuOpen = false;
			}
			if (RenameOpen) {
				ImGui::OpenPopup("Rename"); //imgui ID problems means this has to be done using a bool for some reason idk
				RenameOpen = false;
			}
			ImVec2 center = ImGui::GetMainViewport()->GetCenter(); //makes sure the popup shows in the middle of the viewport everytime
			ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));

			if (ImGui::BeginPopupModal("Save As", NULL, ImGuiWindowFlags_AlwaysAutoResize)) //popup menu that blocks other interactions
			{
				ImGui::Text("Enter the file name you should like to save this hierarchy as\nFiles with the same name will be overwritten");
				ImGui::Separator(); //text prompt

				static char buf[32] = "";

				ImGui::InputText("File Name Here", buf, IM_ARRAYSIZE(buf)); //takes file name as char*
				//ImGui::InputText("File Name Here", &fileName);
				ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0, 0));
				ImGui::PopStyleVar();


				char* s = new char[strlen(buf) + strlen(".txt") + 1];
				strcpy_s(s, strlen(buf) + strlen(".txt") + 1, buf);      //<<---- all this does is add .txt to the end of their filename
				strcat_s(s, strlen(buf) + strlen(".txt") + 1, ".txt");


				if (ImGui::Button("OK", ImVec2(120, 0))) {
					cout << s << endl;
					Runtime::Serializer::SerializeHierarchy(Runtime::EngineRuntime::GetHierarchy(), s);
					//Runtime::FileManager::Serialise(objectManager, s); // actually does the saving when pressed
					ImGui::CloseCurrentPopup();
				}

				ImGui::SetItemDefaultFocus();
				ImGui::SameLine();
				if (ImGui::Button("Cancel", ImVec2(120, 0))) { ImGui::CloseCurrentPopup(); } // cancels out otherwise
				ImGui::EndPopup();
			}


			if (ImGui::BeginPopupModal("Rename", NULL, ImGuiWindowFlags_AlwaysAutoResize)) //popup menu that blocks other interactions
			{
				ImGui::Text("Enter the new name for your object");
				ImGui::Separator(); //text prompt

				static char buf[32] = "";

				ImGui::InputText("Object Name Here", buf, IM_ARRAYSIZE(buf)); //takes file name as char*
				//ImGui::InputText("File Name Here", &fileName);
				ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0, 0));
				ImGui::PopStyleVar();

				if (ImGui::Button("OK", ImVec2(120, 0))) {
					tempObj->ChangeName(buf);
					ImGui::CloseCurrentPopup();
				}

				ImGui::SetItemDefaultFocus();
				ImGui::SameLine();
				if (ImGui::Button("Cancel", ImVec2(120, 0))) { ImGui::CloseCurrentPopup(); } // cancels out otherwise
				ImGui::EndPopup();
			}

		}
		ImGui::End();
	}

	Hierarchy::~Hierarchy()
	{
	}

	void Hierarchy::AddToHierarchy(std::string name) {
		//objects.emplace_back(name);
		Runtime::EngineRuntime::GetHierarchy()->AddObject(name);
	}

	void Hierarchy::LoadIntoHierarchy(int n, Runtime::GameObject* obj, ImGuiTreeNodeFlags base_flags, string* markedForRemoval) {
		static int selection_mask = (1 << 2);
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
				//cout << node_clicked->name.c_str() << endl;
				//update selection
			}

			if (ImGui::BeginPopupContextItem()) // <-- use last item id as popup id
			{
				ImGui::Text("This a popup for \"%s\"!", obj->name.c_str());

				if (ImGui::Button("Remove Object")) {
					if (obj == node_clicked) {
						node_clicked = NULL;
					}
					*markedForRemoval = obj->name;
				}

				if (ImGui::Button("Add New Child")) {
				obj->SetChild(Runtime::EngineRuntime::GetHierarchy()->CreateObject());
				}
					//obj->SetChild(new Runtime::GameObject(&objectManager));
				if (ImGui::Button("Duplicate Object")) {
					Runtime::EngineRuntime::GetHierarchy()->DuplicateObject(obj);
				}

				if (ImGui::Button("Rename Object")) {
					RenameOpen = true;
					tempObj = obj;
				}

				ImGui::EndPopup();
			}
			ImGui::SetItemTooltip("Right-click to open popup menu");//right click opens popup


			if (node_open) //here loads child variables if there are any
			{
				//auto markedForRemoval = obj->children.end();

				for (unsigned int i = 0; i < obj->children.size(); i++)
				{
					LoadIntoHierarchy(i, obj->children[i], base_flags, markedForRemoval);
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
				//cout << node_clicked->name.c_str() << endl;
			}


			if (ImGui::BeginPopupContextItem()) // <-- use last item id as popup id
			{
				ImGui::Text("This a popup for \"%s\"!", obj->name.c_str());

				if (ImGui::Button("Remove Object")) {
					if (obj == node_clicked) {
						node_clicked = NULL;
					}
					*markedForRemoval = obj->name;//objectManager.GetObjects().begin() + n;
					//markedForRemoval = &(objectManager.GetObjects().begin() + n);
				}

				if (ImGui::Button("Add New Child")) {
					obj->SetChild(Runtime::EngineRuntime::GetHierarchy()->CreateObject());
				}
					//obj->SetChild(new Runtime::GameObject(&objectManager));

				if (ImGui::Button("Duplicate Object")){
					Runtime::EngineRuntime::GetHierarchy()->DuplicateObject(obj);
				}

				if (ImGui::Button("Rename Object")) {
					RenameOpen = true;
					tempObj = obj;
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

		Runtime::EngineRuntime::SetHierarchy(Runtime::Serializer::DeserializeFile(str));
		
		//objectManager = Runtime::FileManager::Deserialise(str);
	}
}