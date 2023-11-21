#pragma once

#include <iostream>
#include <fstream>

#include "HierachyManager.h"
#include "Tokenizer.h"
#include "FileFormat.h"

namespace Runtime {
	struct Serializer {
		Serializer();
		virtual ~Serializer();

	#pragma region Serialization
		static void Serialization() {

		}
	#pragma endregion


	#pragma region Deserialisation
	public:
		static HierachyManager DeserializeFile(string fileName) {
			// Create new Hierarchy
			HierachyManager objectManager = HierachyManager();

			// Create and open file
			std::ifstream readOnlyFile(fileName);
			if (readOnlyFile.is_open()) {
				// Read each line in file
				string currentLine = "";
				while (std::getline(readOnlyFile, currentLine)) {
					// Check new line is a new type
					if (FileFormat::IsNewObject(currentLine[0]) && Tokenizer::m_tokens.size() > 0) {
						// Create object type
						FileFormat::CreateNewType(objectManager);
						// Reset token list
						Tokenizer::m_tokens.clear();
					}
					// Tokenize line
					TokenizeLine(currentLine);
				}
				// Create object after exiting file from last line
				FileFormat::CreateNewType(objectManager);
			}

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

				// # Delimiter was found
				if (currentLine[index] == Tokenizer::m_delimiters[0]) {
					// Add to tokenizer
					Tokenizer::m_tokens.push_back(string(1, currentLine[index]));
					index++;
					continue;
				}
				// : Delimiter was found
				else if (currentLine[index] == Tokenizer::m_delimiters[1]) {
					// Add object type (int) to tokenizer
					Tokenizer::m_tokens.push_back(currentToken);
					return; // Continue to next line
				}
				// > Delimiter was found
				else if (currentLine[index] == Tokenizer::m_delimiters[2]) {
					// Add to tokenizer
					currentToken = "";
					Tokenizer::m_tokens.push_back(string(1, currentLine[index]));
					index++;
					continue;
				}
				currentToken += currentLine[index];

				/*
				// Check char is a delimiter
				if (Tokenizer::IsDelimiter(currentLine[index])) {
					// Check whether current token isn't null and add to token list
					
					// Current char is a delimiter - Add to token list
					Tokenizer::m_tokens.push_back(string(1, currentLine[index]));
					currentToken = "";
				}
				else {
					// Not a delimiter so increase current string token
					currentToken += currentLine[index];
				}
				*/

				// Increase index
				index++;
			}
			// Add the current token (end of line)
			if (currentToken != "") { Tokenizer::m_tokens.push_back(currentToken); }
		}
	#pragma endregion
	};
}