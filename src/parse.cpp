#include <string>
#include <string_view>
#include <unordered_map>
#include <cctype>

#include "logic.hpp"
#include "parse.hpp"

enum class TokenID {
	LP, RP,
	AND, OR, NOT, IMP, BIC,
	SYM
};

struct Token {
	TokenID id;
	std::string_view str;
	std::size_t begin;
	std::size_t end;
};

static const std::unordered_map<std::string_view, TokenID> str_id{
	{opAnd, TokenID::AND},
	{opOr, TokenID::OR},
	{opNot, TokenID::NOT},
	{opImp, TokenID::IMP},
	{opBic, TokenID::BIC}
};

static const std::string operators{ "&|!<->" };

// generate a symbol token while incrementing index
static Token readSymbol(std::string_view str, std::size_t& index) {
	// save the beginning of the token
	const std::size_t begin{ index };

	while (index < str.size() && std::isalpha(str[index])) {
		++index;
	}

	return {
		TokenID::SYM,
		str,
		begin,
		index
	};
}

// generate a operator token while incrementing index
static Token readOperator(std::string_view str, std::size_t& index) {
	const std::size_t begin{ index };

	while (index < str.size() && operators.find(str[index]) != std::string::npos) {

		++index;
	}

	const std::string operatorStr{ str.substr(begin, index - begin) };
	TokenID id;
	try {
		id = str_id.at(operatorStr);
	}
	catch (std::out_of_range) {
		throw TokenizationError{ "Unknown operator \"" + operatorStr + "\""};
	}

	return {
		id,
		str,
		begin,
		index
	};
}

std::vector<Token> tokenize(std::string_view str) {
	std::vector<Token> tokens;
	std::size_t index{};

	while (index < str.size()) {
		if (std::isspace(str[index])) {
			++index;
		}
		else if (str[index] == '(') {
			tokens.emplace_back(
				TokenID::LP,
				str,
				index,
				++index
			);
		}
		else if (str[index] == ')') {
			tokens.emplace_back(
				TokenID::RP,
				str,
				index,
				++index
			);
		}
		// check for symbol
		else if (std::isalpha(str[index])) {
			tokens.push_back(readSymbol(str, index));
		}
		// check for operator
		else if (operators.find(str[index] != std::string::npos)) {
			tokens.push_back(readOperator(str, index));
		}
		else {
			throw TokenizationError{ 
				"Illegal character \"" + std::string(1, str[index]) + "\" at "
				"position " + std::to_string(index)
			};
		}
	}

	return tokens;
}

//LogicPtr construct(
//	std::vector<Token> tokenList,
//	std::size_t begin,
//	std::size_t end,
//	PreIndexType preIndex = -1
//) {
//
//}