#pragma once
#include <iostream>
#include <fstream>

#include "../Runtime/HierachyManager.h"
#include "../Runtime/GameObject.h"
#include "Tokenizer.h"

// Component includes
#include "TransformComponent.h"

namespace Runtime {
	struct FileManager {
		FileManager();
		virtual ~FileManager() = 0;

		static void Serialise(HierachyManager& hierarchy, string fileName) {
			// Use std::ofstream - Writing to file

			// Find / Create a file on the name
			if (fileName == "") { fileName = "TTE_Project.txt"; }
			std::ofstream file(fileName);
			
			// Delimiter
			const char* delimiter = new char[6] { "[]{}," };

			// Loop all objects within the Hierarchy
			string currentLine = "";
			for (int i = 0; i < hierarchy.GetObjects().size(); i++) {
				// Serialise Object
				currentLine.clear();
				
				// Pass in object (It will recurse through all its children and their components)
				WriteObjectToLine(currentLine, *hierarchy.GetObjects()[i]);
				file << currentLine << std::endl;
			}
		}
		static HierachyManager Deserialise(string fileName)
		{
			// Create Hierarchy
			HierachyManager objectManager = HierachyManager();
			// Create and open file
			std::ifstream readonlyFile(fileName);
			if (readonlyFile.is_open()) {
				// Read over file
				const char* delimiter = new char[6] { "[]{}," }; // Create delimiter

				string currentLine;
				while (std::getline(readonlyFile, currentLine)) {
					// Each line is all the data for a single gameobject
					objectManager.AddObject("initialObj");
					size_t currentIndex = 0;
					ReadLine(delimiter, objectManager, objectManager.FindObject("initialObj"), currentLine, currentIndex);
				}
			}
			
			// Close file
			readonlyFile.close();
			return objectManager;
		}
	private:
		static void WriteObjectToLine(string& currentLine, GameObject& currentObject) {
			// Add child to line
			currentLine += currentObject.name + "[";
			// Add components of child to line
			/* LOOP ALL COMPOENTS
			*	For each component - Write name and loop its data (write data and seperate with ',' delimiter)
			*/
			for (int i = 0; i < 2; i++) {
				currentLine += "ComponentName" + to_string(i) + "{";
				// Add component data
				currentLine += "ComponentData" + to_string(0) + ",";
				currentLine += "ComponentData" + to_string(1);
				// Close off component
				currentLine += '}';
			}

			// Check if object has child (enter function if it does)
			/* TEST / TEMP CODE :
			* for (int chid = 0; child < childObj.children.count; chid++) {
			*	ENTER FUNCTION WITH CHILD OBJECT
			* }
			*/
			for (int i = 0; i < currentObject.GetChildren().size(); i++) {
				// Enter function
				WriteObjectToLine(currentLine, *currentObject.GetChildByIndex(i));
			}
			// Close off object with delimiter ']'
			currentLine += ']';
			return;
		}


		static bool IsDelimiter(char x)
		{
			return x == ',' || x == '[' || x == ']' || x == '{' || x == '}';
		}

		static bool ReadLine(const char* delimiter, HierachyManager& objectManager, GameObject* currentObject, string& const currentLine, size_t& currentIndex)
		{
			// Function will return 'true' when the end of the line is met (this will recurse back up)

			// Tokeniser
			std::vector<string> tokens;
			int index = 0;
			string currentToken = "";
			while (index < currentLine.length()) {
				// Check char is a delimiter

				if (IsDelimiter(currentLine[index])) {
					if (currentToken == "") { index++; continue; }
					tokens.push_back(currentToken);
					currentToken=string(1,currentLine[index]);
					tokens.push_back(currentToken);
					currentToken = "";
				}
				else {
					// Add char to current token
					currentToken += currentLine[index];
				}
				index++;
			}
			tokens.push_back("TEST");

			// Check for end of line
			if (currentIndex > currentLine.length()) { return true; }

			// Convert line to char array to search for delimiter
			string lineFromPos = currentLine.substr(currentIndex, currentLine.length()); // Get line from currentPos
			int32_t lineSize = lineFromPos.length() + 1;
			char* pCharLine = new char[lineSize]; // Create char array size
			strcpy_s(pCharLine, lineSize, lineFromPos.c_str()); // Copy string to char array (contains buffer to prevent string copy overflow - lineSize)
			size_t delimiterIndex = strcspn(pCharLine, delimiter); // Get index of delimiter

			// Get substring up to delimiter 
			string subStr = currentLine.substr(currentIndex, delimiterIndex);

			// Check delimiter
			char foundChar = currentLine[currentIndex + delimiterIndex];
			if (foundChar == delimiter[0]) {
				// Delimiter: [
				// Check object is child or first object on line
				if (currentObject->name == "initialObj") {
					std::cout << "\n Renamed Initial Object - Named: " << subStr << std::endl;
					currentObject->ChangeName(subStr);
				}
				else {
					std::cout << "\nParent Object - Named: " << currentObject->name << std::endl;

					std::cout << "Added Child Object - Named: " << subStr << std::endl;
					// Add child to object

					//currentObject->AddChild(new GameObject(&objectManager, subStr));
					// Set current object to child
					currentObject = currentObject->GetChildByIndex(currentObject->children.size() - 1);
				}
				// Update current index
				currentIndex += delimiterIndex + 1;
				if (ReadLine(delimiter, objectManager, currentObject, currentLine, currentIndex)) { return true; }
			}
			else if (foundChar == delimiter[1]) {
				// Delimiter: ]

				// Move up an object in the hierarchy (object parent)
				if (currentObject->GetParent() == nullptr) { std::cout << "NULL PARENT:" << std::endl; return true; } // No parent... return true as at end of line
				else {
					std::cout << "\nGO UP TO PARENT: " << currentObject->GetParent()->name << std::endl;
					currentObject = currentObject->GetParent();	// Move up to parent
					currentIndex += delimiterIndex + 1;
					if (ReadLine(delimiter, objectManager, currentObject, currentLine, currentIndex)) { return true; }
				}
			}
			else if (foundChar == delimiter[2]) {
				// Delimiter: {
				// Create component depending on name
				std::cout << "\tComponent added: \t\t" << subStr << std::endl;
				currentIndex += delimiterIndex + 1;
				if (ReadLine(delimiter, objectManager, currentObject, currentLine, currentIndex)) { return true; }
			}
			else if (foundChar == delimiter[3]) {
				// Delimiter: }
				
				// Component data
				std::cout << "\tAdding final Component Data: \t" << subStr << std::endl;
				currentIndex += delimiterIndex + 1;
				if (ReadLine(delimiter, objectManager, currentObject, currentLine, currentIndex)) { return true; }
			}
			else if (foundChar == delimiter[4]) {
				// Delimiter: ,

				// Component data
				std::cout << "\tAdding Component Data: \t\t" << subStr << std::endl;
				currentIndex += delimiterIndex + 1;
				if (ReadLine(delimiter, objectManager, currentObject, currentLine, currentIndex)) { return true; }
			}
			return false;
		}

		static void CreateComponent(string componentName, const char* componentData[], GameObject& currentObject) {

			/*
			// Check for compoenent type
			if (componentName == "TransformComponent") {
				// Transform component is already assigned on object instantiation (So only assign data to component as it already exists)
				TransformComponent* component = dynamic_cast<TransformComponent*>(currentObject.GetComponent<TransformComponent>());
				if (component != nullptr) {
					// Transform component has 2 types of data saved
					component->yPos = atof(componentData[0]);
					component->xPos = atof(componentData[1]);
				}

				std::cout << "CREATED TRANSFORM COMPONENT" << std::endl;
				return;
			}
			*/

		}
	};
}