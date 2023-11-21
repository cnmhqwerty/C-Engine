#pragma once

#include "Tokenizer.h"
#include "HierachyManager.h"

namespace Runtime {
	struct FileFormat {
		static bool IsNewObject(char i) {
			// Return true if current char is '#' delimiter
			return i == Tokenizer::m_delimiters[0];
		}

		static void CreateNewType(HierachyManager& objectManager) {
			//sm_readType = Types::None;

			// Set iterator to first element
			Tokenizer::ResetTokenIterator();
			if (*Tokenizer::m_tokenIt == string(1, Tokenizer::m_delimiters[0]))	// # Delimiter
			{

				int type = Tokenizer::GetTokenInt();
				switch (type) {
				case 1:
					// GameObject
					objectManager.AddObject(
						Tokenizer::NextTokenString(),	// Name
						Tokenizer::NextTokenInt(),		// ID
						Tokenizer::NextTokenString()	// Tag
					);
				}
			}

		}
	};
}