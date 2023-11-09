#include "stdafx.h"
#include "Editor.h"
#include "Hierarchy.h"

#include "../Runtime/HierachyManager.h"
#include "../Runtime/GameObject.h"


#include <vector>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include <fstream>

namespace Editor {
	std::vector<Runtime::GameObject*> objects;
	Runtime::HierachyManager objectManager = Runtime::HierachyManager();
	/*std::vector<hierarchy_objects> objects;
	std::vector<hierarchy_objects> tempObjects;*/

	int count = 0;

	hierarchy::hierarchy()
	{

		if (ImGui::Begin("Hierarchy"))
		{
			ImGui::SeparatorText("Tools");
			if (ImGui::Button("Add Object")) {
				objectManager.AddObject();
				//count++;//////////////////
				//objects.emplace_back("object" + std::to_string(count));
			}

			ImGui::SeparatorText("Objects");
			static int selected = -1;
			static ImGuiTreeNodeFlags base_flags = ImGuiTreeNodeFlags_OpenOnDoubleClick;
			objects = objectManager.objects;
			unsigned int obSize = objects.size();
			//tempObjects = objects;

			auto markedForRemoval = objects.end();

			for (unsigned int n = 0; n < obSize; n++)
			{
				static int selection_mask = (1 << 2);
				int node_clicked = -1;
				// Disable the default "open on single-click behavior" + set Selected flag according to our selection.
				// To alter selection we use IsItemClicked() && !IsItemToggledOpen(), so clicking on an arrow doesn't alter selection.
				ImGuiTreeNodeFlags node_flags = base_flags;
				const bool is_selected = (selection_mask & (1 << n)) != 0;
				if (is_selected)
					node_flags |= ImGuiTreeNodeFlags_Selected;
				bool node_open = ImGui::TreeNodeEx((void*)(intptr_t)n, node_flags, objects[n]->name.c_str(), n);
				if (ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen())
					node_clicked = n; if (ImGui::BeginPopupContextItem()) // <-- use last item id as popup id
				{
					ImGui::Text("This a popup for \"%s\"!", objects[n]->name.c_str());
					if (ImGui::Button("Remove Object"))
					{
						markedForRemoval = objects.begin() + n;
						//objects.erase(objects.begin() + n);
						//objectManager.RemoveObject((*(objects.begin() + n))->name);
					}
					//tempObjects.erase(tempObjects.begin() + n);/////////////////
					ImGui::EndPopup();
				}
				ImGui::SetItemTooltip("Right-click to open popup");
				if (node_open)
				{
					if (ImGui::Selectable("Blah blah\nBlah Blah"), selected == n) {
						selected = n;
					}node_clicked = n; if (ImGui::BeginPopupContextItem()) // <-- use last item id as popup id
					{
						ImGui::Text("This a popup for \"%s\"!", objects[n]->name.c_str());
						if (ImGui::Button("Remove Object"))
							std::cout << "removed" << std::endl;
						ImGui::EndPopup();
					}
					ImGui::TreePop();
				}
			}
			//objects = tempObjects;

			//objects.erase(markedForRemoval);
			if (markedForRemoval != objects.end())
				objectManager.RemoveObject((*markedForRemoval)->name);
		}
		ImGui::End();
	}

	

void Hierarchy::runHierarchy()
{
    if (ImGui::Begin("Hierarchy"))
    {
        ImGui::SeparatorText("Tools");
        if (ImGui::Button("Add Object")) {
            count++;
            objects.emplace_back("object" + std::to_string(count));
        }
        
        ImGui::SeparatorText("Objects");
        static int selected = -1;
        static ImGuiTreeNodeFlags base_flags = ImGuiTreeNodeFlags_OpenOnDoubleClick;
        tempObjects = objects;
        for (unsigned int n = 0; n < objects.size(); n++)
        {                
                    static int selection_mask = (1 << 2);
                    int node_clicked = -1;
                        // Disable the default "open on single-click behavior" + set Selected flag according to our selection.
                        // To alter selection we use IsItemClicked() && !IsItemToggledOpen(), so clicking on an arrow doesn't alter selection.
                        ImGuiTreeNodeFlags node_flags = base_flags;
                        const bool is_selected = (selection_mask & (1 << n)) != 0;
                        if (is_selected)
                            node_flags |= ImGuiTreeNodeFlags_Selected;//allows for right click popup box
                            bool node_open = ImGui::TreeNodeEx((void*)(intptr_t)n, node_flags, objects[n].name.c_str(), n);//actually adds the node

                            if (ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen())
                                node_clicked = n;//opens node children

                            if (ImGui::BeginPopupContextItem()) // <-- use last item id as popup id
                                {
                                    ImGui::Text("This a popup for \"%s\"!", objects[n].name.c_str());
                                    if (ImGui::Button("Remove Object"))
                                        tempObjects.erase(tempObjects.begin() + n);
                                    ImGui::EndPopup();
                                }
                            ImGui::SetItemTooltip("Right-click to open popup");//right click opens popup


                            if (node_open) //here adds child variables
                            {
                                if (ImGui::Selectable("Blah blah\nBlah Blah"), selected == n) {
                                    selected = n;
                                }node_clicked = n; if (ImGui::BeginPopupContextItem()) // <-- use last item id as popup id
                                {
                                    ImGui::Text("This a popup for \"%s\"!", objects[n].name.c_str());
                                    if (ImGui::Button("Remove Object"))
                                        std::cout << "removed" << std::endl;
                                    ImGui::EndPopup();
                                }
                                ImGui::TreePop();
                            }
                        
        }
        objects = tempObjects; //objects removed from temp for looping, set objects to match these removed
    }
        ImGui::End();
}

Hierarchy::~Hierarchy()
{
}

void Hierarchy::AddToHierarchy(std::string name) {
    objects.emplace_back(name);
}

void Hierarchy::save() {

    std::ofstream outputFile("objects.txt");
    std::string contentOut;

    //update characters
    for (unsigned int n = 0; n < objects.size(); n++)
    {
        contentOut += objects[n].name.c_str(); //writes name
        contentOut += ','; //adds , as delimiter
    }

    std::cout << contentOut << std::endl;

    if (outputFile.is_open()) { //checks and opens if not open
        outputFile << contentOut; //writes out to the file

        // serialisation


        outputFile.close();
    }
    else {
        // Create new file and serialize data into it
    }
}

void Hierarchy::open() {
    std::ifstream inputFile("objects.txt");
    std::string contentIn;

    if (inputFile.is_open()) {
        objects.clear(); //empties current hierarchy
        inputFile >> contentIn;
        std::string delimiter = ",";
        size_t pos = 0;
        std::string token;
        while ((pos = contentIn.find(delimiter)) != std::string::npos) { // loops file contents, separating by delimiter
            token = contentIn.substr(0, pos);
            std::cout << token << std::endl;
            contentIn.erase(0, pos + delimiter.length());
            std::cout << contentIn << std::endl;
            AddToHierarchy(token); //adds each object from file back to hiierarchy
        }
        if (contentIn.length() > 0) { AddToHierarchy(contentIn); }//adds last from file if it isnt empty
        inputFile.close();
    }


}