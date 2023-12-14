#pragma once
#include <iostream>
#include <fstream>

#include "EngineRuntime.h"
#include "HierachyManager.h"
#include "Tokenizer.h"
#include "FileFormat.h"

namespace Runtime {
	struct Serializer {
		Serializer();
		virtual ~Serializer();
	private:
		static std::string m_tagFileName;
	public:
	#pragma region Serialization
		static void SerializeTags(Runtime::TagManager* tagManager) {
			// Serialize tags from RuntimeEngine
			std::ofstream writeToFile(m_tagFileName);

			// Loop tag manager
			std::list<TagProperty*>::iterator currentTag = tagManager->GetTags()->begin();
			//currentTag = tagManager.GetTags().begin();

			if (writeToFile.is_open()) {
				// Tag name & length
				writeToFile << "Tags: " << std::to_string(tagManager->GetLength()) << std::endl;

				// Write all tags
				while (currentTag != tagManager->GetTags()->end()) {
					writeToFile << (*currentTag)->GetName() << " > " << std::to_string((*currentTag)->GetTagID()) << std::endl;
					currentTag++;
				}
			}
		}

		static void SerializeHierarchy(HierachyManager* objectManager, string fileName) {
			// Serialize the TagManager
			// Read through hierarchy 
			if (fileName == "") { fileName = "Project1.txt"; }
			std::ofstream writeToFile(fileName);	// Will create a file if one doesn't exist

			if (writeToFile.is_open()) {
				// Before saving hierarchy, save current ID
				writeToFile << "@" << objectManager->GetCurrentID() << ":" << std::endl;
				// Loop through hierarchy
				for (int i = 0; i < objectManager->GetObjects().size(); i++) {
					// For each object:
					LoopObjectChildren(writeToFile, objectManager->GetObjects()[i]);
				}
			}
			writeToFile.close();
		}

	private:
		static void LoopObjectChildren(std::ofstream& file, GameObject* currentObject) {
			// Serialise object to correct format
			//FileFormat::SerializeObject(file, currentObject);
			FileFormat::SerializeGameObject(file, currentObject);

			// Recurse through all children
			for (int i = 0; i < currentObject->children.size(); i++) {
				LoopObjectChildren(file, currentObject->GetChildByIndex(i));
			}
		}
	#pragma endregion


	#pragma region Deserialisation
	public:
		static TagManager* DeserializeTags() {
			// Deserialize tags from file
			TagManager* tagManager = new TagManager();

			std::ifstream readOnlyFile(m_tagFileName);
			if (readOnlyFile.is_open()) {
				// Read each line
				std::string currentLine;
				while (std::getline(readOnlyFile, currentLine)) {

					// Find tag length
					if (currentLine.find("Tags:") != std::string::npos) {
						// get index
						size_t index = currentLine.find(":") + 2;
						std::string tagSize = currentLine.substr(index, currentLine.length() - index);
						tagManager->SetLength(atoi(tagSize.c_str()));
						continue;
					}

					// Check tag name
					if (currentLine.find(">") != std::string::npos) {

						uint32_t tagID;
						std::string tagName;
						// Get name
						tagName = currentLine.substr(0, currentLine.find(">") - 1);

						// Get ID
						tagID = atoi(currentLine.substr(currentLine.find(">") + 1, currentLine.length() - currentLine.find(">") + 1).c_str());
						tagManager->SetTagName(tagID, tagName);
					}
				}
			}
			return tagManager;
		}
		static HierachyManager* DeserializeFile(wstring fileName) {
			// Create new Hierarchy
			HierachyManager *objectManager = new HierachyManager();

			//Runtime::EngineRuntime::SetHierarchy(&Runtime::Serializer::DeserializeFile(str));

			// Create and open file
			std::ifstream readOnlyFile(fileName);
			if (readOnlyFile.is_open()) {
				// Read each line in file
				string currentLine = "";
				bool foundObjData = false;
				while (std::getline(readOnlyFile, currentLine)) {
					
					// Check start of file was read
					if (FileFormat::IsStartOfFile(currentLine[0])) {
						// Tokenize line ( @ delimiter )
						TokenizeLine(currentLine);
						// Assign current in by skipping to following iterator and grabbing the value
						Tokenizer::ResetTokenIterator();
						objectManager->SetCurrentID(Tokenizer::GetTokenInt());
						Tokenizer::m_tokens.clear();
						continue;
					}
					// Check new line is a new type
					if (FileFormat::IsNewObjectType(currentLine[0]) && Tokenizer::m_tokens.size() > 0) {
						foundObjData = true;
						// Create object type
						FileFormat::DeserializeType(objectManager);
						// Reset token list
						Tokenizer::m_tokens.clear();
					}
					// Tokenize line
					TokenizeLine(currentLine);
				}
				// Prevent error when file has no object data
				if (foundObjData) {
					// Create object after exiting file from last line
					FileFormat::DeserializeType(objectManager);
				}
			}
			// Return the populated hierarchy (objectManager)
			readOnlyFile.close();
			return objectManager;
		}

	private:
		static void TokenizeLine(string currentLine) {
			// Loop through chars in line
			int index = 0;
			string currentToken = "";
			while (index < currentLine.length()) {
				// Check char is a space - continue to next element if it is
				if (currentLine[index] == ' ') {
					// Check whether token should be added
					index++;
					continue;
				}

				// @ Delimiter was found
				if (currentLine[index] == Tokenizer::m_delimiters[0]) {
					// Add to tokenizer
					Tokenizer::m_tokens.push_back(string(1, currentLine[index]));
					index++;
					continue;	// Return and move onto next line
				}
				// # Delimiter was found
				if (currentLine[index] == Tokenizer::m_delimiters[1]) {
					// Add to tokenizer
					Tokenizer::m_tokens.push_back(string(1, currentLine[index]));
					index++;
					continue;
				}
				// : Delimiter was found
				else if (currentLine[index] == Tokenizer::m_delimiters[2]) {
					// Add object type (int) to tokenizer
					Tokenizer::m_tokens.push_back(currentToken);
					return; // Continue to next line
				}
				// > Delimiter was found
				else if (currentLine[index] == Tokenizer::m_delimiters[3]) {
					// Add to tokenizer
					currentToken = "";
					Tokenizer::m_tokens.push_back(string(1, currentLine[index]));
					index++;
					continue;
				}
				currentToken += currentLine[index];
				// Increase index
				index++;
			}
			// Add the current token (end of line)
			if (currentToken != "") { Tokenizer::m_tokens.push_back(currentToken); }
		}
	#pragma endregion
	};
}