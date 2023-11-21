#pragma once
#include <vector>
#include <string>
#include <stack>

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
		static void ResetTokenIterator() { m_tokenIt = m_tokens.begin(); }
		static void NextIterator() { ++Tokenizer::m_tokenIt; }

		// Token Functions
		static uint32_t GetTokenInt() { return atoi((*++Tokenizer::m_tokenIt).c_str()); }

		// Next Token Functions
		static std::string NextTokenString() { NextIterator(); return *++Tokenizer::m_tokenIt; }
		static uint32_t NextTokenInt() { NextIterator(); return atoi((*++Tokenizer::m_tokenIt).c_str()); }
		static float NextTokenFloat() { NextIterator(); return atof((*++Tokenizer::m_tokenIt).c_str()); }
		static bool NextTokenBool() { NextIterator(); return atoi((*++Tokenizer::m_tokenIt).c_str()) == 0 ? false : true; }
	};
}