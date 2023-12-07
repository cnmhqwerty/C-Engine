#pragma once
#include <vector>
#include <string>

namespace Runtime {
	struct Tokenizer {
		Tokenizer();
		virtual ~Tokenizer();
		// Variables
		static std::vector<std::string> m_tokens;
		static std::vector<std::string>::iterator m_tokenIt;
		static const char* m_delimiters;

		static bool IsDelimiter(char i) {
			return i == m_delimiters[0] || i == m_delimiters[1] || i == m_delimiters[2];
		}
		static void ResetTokenIterator() { Tokenizer::m_tokenIt = Tokenizer::m_tokens.begin(); }

		// Token Functions
		static uint32_t GetTokenInt() { return atoi((*++Tokenizer::m_tokenIt).c_str()); }

		// Next Token Functions
		static std::string NextTokenString() { NextIterator(); return *NextIterator(); }
		static const char* NextTokenChar() { NextIterator(); return NextIterator()->c_str(); }
		static uint32_t NextTokenInt() { NextIterator(); return atoi((*NextIterator()).c_str()); }
		static float NextTokenFloat() { NextIterator(); return atof((*NextIterator()).c_str()); }
		static bool NextTokenBool() { NextIterator(); return atoi((*NextIterator()).c_str()) == 0 ? false : true; }

	private:
		static std::vector<std::string>::iterator NextIterator() { return ++Tokenizer::m_tokenIt; }
	};
}