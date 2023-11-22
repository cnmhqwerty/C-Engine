#include "stdafx.h"
#include "Tokenizer.h"

// Setup static variables
std::vector<std::string> Runtime::Tokenizer::m_tokens = std::vector<std::string>();
std::vector<std::string>::iterator Runtime::Tokenizer::m_tokenIt = Runtime::Tokenizer::m_tokens.begin();
const char* Runtime::Tokenizer::m_delimiters = "@#:>";

Runtime::Tokenizer::Tokenizer()
{
}

Runtime::Tokenizer::~Tokenizer()
{
}
