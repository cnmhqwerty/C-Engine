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
		static void SerializeTags() {
			// Serialize tags from RuntimeEngine
			std::ofstream writeToFile(m_tagFileName);

			// Loop tag manager
			TagManager tagManager = *Runtime::EngineRuntime::GetTagManager();
			std::list<TagProperty*>::iterator currentTag = tagManager.GetTags().begin();

			if (writeToFile.is_open()) {
				// Tag name & length
				writeToFile << "Tags: " << std::to_string(tagManager.GetLength()) << std::endl;

				// Write all tags
				while (currentTag != tagManager.GetTags().end()) {
					writeToFile << (*currentTag)->GetName() << " > " << std::to_string((*currentTag)->GetTag()) << std::endl;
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
		static HierachyManager* DeserializeFile(wstring fileName) {
			// Create new Hierarchy
			HierachyManager *objectManager = new HierachyManager();


			//Runtime::EngineRuntime::SetHierarchy(&Runtime::Serializer::DeserializeFile(str));

			// Create and open file
			std::ifstream readOnlyFile(fileName);
			if (readOnlyFile.is_open()) {
				// Read each line in file
				string currentLine = "";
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
						// Create object type
						FileFormat::DeserializeType(objectManager);
						// Reset token list
						Tokenizer::m_tokens.clear();
					}
					// Tokenize line
					TokenizeLine(currentLine);
				}
				// Create object after exiting file from last line
				FileFormat::DeserializeType(objectManager);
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