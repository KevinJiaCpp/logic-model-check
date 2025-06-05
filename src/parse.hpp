#pragma once

#include <stdexcept>
#include <vector>

LogicPtr parse(std::string_view);

class ParseError : public std::invalid_argument {
public:
	ParseError(const std::string& prompt) :
		std::invalid_argument{ prompt }
	{
	}
};

class TokenizationError : public ParseError {
public:
	TokenizationError(const std::string& prompt) :
		ParseError{ "Tokenization Error: " + prompt }
	{
	}
};

class ConstructionError : public ParseError {
public:
	ConstructionError(const std::string& prompt) :
		ParseError{ "Construction Error: " + prompt }
	{
	}
};