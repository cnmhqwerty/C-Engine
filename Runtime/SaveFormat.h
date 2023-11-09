#pragma once
#include <iostream>
#include <fstream>

#include "../Runtime/HierachyManager.h"
#include "../Runtime/GameObject.h"

namespace Runtime {
	class FileManager {
		FileManager();
		virtual ~FileManager() = 0;

		static void Serialise() {
		}
		static void Deserialise() {
			Runtime::HierachyManager objectManager = Runtime::HierachyManager();
			std::ifstream inputFile("objects.txt");
			std::string contentIn;

			if (inputFile.is_open()) {
				objectManager = Runtime::HierachyManager(); //empties current hierarchy
				inputFile >> contentIn;
				std::string delimiter = ", { } [ ]";
				size_t pos = 0;
				std::string token;
				//need to find delimiters


				while ((pos = contentIn.find("]") != std::string::npos)) { // loops file contents, separating by delimiter
					token = contentIn.substr(0, pos); //makes substring for game object
					std::cout << token << std::endl; //print string for first game object
					contentIn.erase(0, pos + delimiter.length()); //remove gameobject from file input
					std::cout << contentIn << std::endl; //prints whats left of folder input




					//objectManager.AddObject(token);
					//AddToHierarchy(token); //adds each object from file back to hierarchy
				}
				if (contentIn.length() > 0) { objectManager.AddObject(contentIn); /*AddToHierarchy(contentIn); */ }//adds last from file if it isnt empty
				inputFile.close();
			}
		}
	};
}