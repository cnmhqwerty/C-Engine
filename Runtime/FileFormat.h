#pragma once

#include "Tokenizer.h"
#include "HierachyManager.h"

namespace Runtime {
	struct FileFormat {
		static bool IsNewObjectType(char i) {
			// Return true if current char is '#' delimiter
			return i == Tokenizer::m_delimiters[1];
		}

		static bool IsStartOfFile(char i) {
			// Return true if current char is '@' delimiter
			return i == Tokenizer::m_delimiters[0];
		}

		static void CreateNewType(HierachyManager& objectManager) {
			// Set iterator to first element
			Tokenizer::ResetTokenIterator();
			if (*Tokenizer::m_tokenIt == string(1, Tokenizer::m_delimiters[1]))	// # Delimiter
			{
				// Find type and create object
				int type = Tokenizer::GetTokenInt();
				switch (type) {
				case 1:	// GameObject
					CreateGameObject(objectManager);
					break;
				case 2:	// Transform Component
					break;
				case 3:	// Physics Component
					break;
				case 4:	// Sprite Renderer Component
					break;
				case 5:	// Audio Component
					break;
				case 6:	// Script Component
					break;
				}
			}
		}
	private:
		static void CreateGameObject(HierachyManager& objectManager) {
			// Create GameObject
			string objName = Tokenizer::NextTokenString();
			uint32_t id = Tokenizer::NextTokenInt();
			string tag = Tokenizer::NextTokenString();
			uint32_t parentID = Tokenizer::NextTokenInt();
			objectManager.AddObject(
				objName,	// Name
				id,			// ID
				tag,		// Tag
				parentID	// Parent ID
			);
		}
	};
}