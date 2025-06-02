#pragma once

#include <stdexcept>
#include <vector>

class ParseError : std::invalid_argument {
public:
	ParseError(const std::string& prompt) :
		std::invalid_argument{ prompt }
	{
	}
};

class TokenizationError : ParseError {
public:
	TokenizationError(const std::string& prompt) :
		ParseError{ "Tokenization Error: " + prompt }
	{
	}
};

class ConstructionError : ParseError {
public:
	ConstructionError(const std::string& prompt) :
		ParseError{ "Construction Error: " + prompt }
	{
	}
};