#include <array>
#include <string>
#include <string_view>
#include <unordered_map>
#include <cctype>
#include <cassert>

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

using TokenList = std::vector<Token>;

class TokenSegment {
private:
	const TokenList& tokenList;
	const std::size_t begin;
	const std::size_t end;

	bool validateIndex(std::size_t index) const {
		return index >= begin || index < end;
	}
public:
	TokenSegment(const TokenList& tokenList, std::size_t begin, std::size_t end) :
		tokenList{ tokenList },
		begin{ begin },
		end{ end }
	{
		assert(end <= tokenList.size());
		assert(begin <= end);
	}

	TokenSegment(const TokenList& tokenList) :
		tokenList{ tokenList },
		begin{ 0 },
		end{ tokenList.size() }
	{
		
	}

	inline std::size_t getBegin() const { return begin; }
	inline std::size_t getEnd() const { return end; }

	TokenSegment subSegment(std::size_t a, std::size_t b) const {
		if (validateIndex(a) && validateIndex(b) && a <= b) {
			return {
				tokenList,
				a,
				b,
			};
		}
		else {
			throw std::invalid_argument{
				"Segementation Fault"
			};
		}
	}

	Token operator[](std::size_t index) const {
		if (validateIndex(index)) {
			return tokenList[index];
		}
		else {
			throw std::out_of_range{ "Unable to access tokens outside the segment." };
		}
	}

	Token firstToken() const {
		return tokenList[begin];
	}

	Token lastToken() const {
		return tokenList[end - 1];
	}

	std::size_t size() const {
		return end - begin;
	}

	bool nonEmpty() const {
		return size() > 0;
	}
};

static const std::unordered_map<std::string_view, TokenID> str_id{
	{opAnd, TokenID::AND},
	{opOr, TokenID::OR},
	{opNot, TokenID::NOT},
	{opImp, TokenID::IMP},
	{opBic, TokenID::BIC}
};

static const std::string operators{ "&|!<->" };

/* Tokenization */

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

	std::string operatorStr;
	TokenID id;

	while (index < str.size() && operators.find(str[index]) != std::string::npos) {
		operatorStr = std::string{ str.substr(begin, ++index - begin) };

		auto it = str_id.find(operatorStr);
		if (it != str_id.end()) {
			id = it->second;
			return {
				id,
				str,
				begin,
				index
			};
		}
		
	}

	throw TokenizationError{ "Unknown operator \"" + operatorStr + "\""};	

}

static TokenList tokenize(std::string_view str) {
	TokenList tokens;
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
		else if (operators.find(str[index]) != std::string::npos) {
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

/* Construction */

// construction helper functions

//adjuct parensDepth without detecting illegal parentheses
static void consumeParens(const Token& token, int& parensDepth) {
	if (token.id == TokenID::LP) {
		++parensDepth;
	}
	else if (token.id == TokenID::RP) {
		--parensDepth;
	}
}

// adjust parensDepth and throw a ConstructionError if detected illegal parentheses
static void handleParens(const Token& token, int& parensDepth) {
	consumeParens(token, parensDepth);
	if (parensDepth < 0) {
		throw ConstructionError{
			"Mismatched parentheses at position " + std::to_string(token.begin)
		};
	}
}


// A segment is called "suspended" if it is entirely wrapped in a pair of parentheses

// returns whether the whole segment is wraped in a single parentheses
// throw errors if illegal parentheses are detected

// All the error handling regarding parentheses is promised 
// to be done if the validateParens function if called.
static bool validateParens(const TokenSegment& segment) {
	int parensDepth{};
	bool suspended{ true };

	// check the first token
	// If the first token is not a left parentheses,
	// the segment is not suspended
	handleParens(segment.firstToken(), parensDepth);
	if (parensDepth == 0) {
		suspended = false;
	}

	// check the inbetweem tokens
	// If at any time parensDepth becomes zero in the middle of the segment,
	// the segment is not suspended.
	for (std::size_t i{ segment.getBegin() + 1 }; i < segment.getEnd() - 1; i++) {
		handleParens(segment[i], parensDepth);
		if (parensDepth == 0) {
			suspended = false;
		}
	}

	// check the last token
	// Do not check whether parensDepth become zero because that doesn't affect
	// whether or not the segment is suspended.
	handleParens(segment.lastToken(), parensDepth);


	if (parensDepth > 0) {
		throw ConstructionError{
			"Unclosed parentheses"
		};
	}

	return suspended;
}

static LogicPtr construct(const TokenSegment&, PreIndexType = -1);

/* Extraction Functions */

// Warning:
// Token segments should be validated before passed to any extraction functions

// Most error handling is done in the construction function.
// Extraction functions are not responsible for throwing any errors.

// The precedence indices passed to the extraction functions and the construction function mark
// that to which level of precedence the token list is already processed.
// At every removal of parentheses, the precedence index to set back to -1

// Empty token segments should not be passed to an extraction function.
// Instead, they should be handled in the construction function.

// Extraction functions will forward to another construction function if
// the specified operators are found.

static std::vector<LogicPtr> extractMulti(const TokenSegment& segment, TokenID operatorID, PreIndexType preIndex, bool& found) {
	assert(segment.nonEmpty());
	std::vector<LogicPtr> sublogics;
	std::size_t begin{ segment.getBegin() };
	std::size_t index{ segment.getBegin() };
	int parensDepth{};

	found = false;

	while (index < segment.getEnd()) {
		consumeParens(segment[index], parensDepth);
		if (parensDepth == 0 && segment[index].id == operatorID) {
			found = true;
			sublogics.push_back(construct(segment.subSegment(begin, index), preIndex));
			begin = index + 1;
		}

		++index;
	}

	if (found) {
		sublogics.push_back(construct(segment.subSegment(begin, index), preIndex));
	}

	return sublogics;
}

static std::array<LogicPtr, 2> extractDouble(const TokenSegment& segment, TokenID operatorID, PreIndexType preIndex, bool& found) {
	assert(segment.nonEmpty());
	std::size_t index{ segment.getBegin() };
	int parensDepth{};

	found = false;

	while (index < segment.getEnd()) {
		consumeParens(segment[index], parensDepth);
		if (parensDepth == 0 && segment[index].id == operatorID) {
			found = true;
			return {
				construct(segment.subSegment(segment.getBegin(), index), preIndex),
				construct(segment.subSegment(index + 1, segment.getEnd()), preIndex)
			};
		}

		++index;
	}

	return {};
}

static LogicPtr extractSingle(const TokenSegment& segment, TokenID operatorID, PreIndexType preIndex, bool& found) {
	assert(segment.nonEmpty());
	if (segment.firstToken().id == operatorID) {
		found = true;
		return construct(segment.subSegment(segment.getBegin() + 1, segment.getEnd()), preIndex);
	}
	else {
		found = false;
		return nullptr;
	}
	
}

/* Construction Function */

static LogicPtr createSymbol(const Token& symToken) {
	if (symToken.id == TokenID::SYM) {
		return std::make_shared<Symbol>((std::string)symToken.str.substr(symToken.begin, symToken.end - symToken.begin));
	}
	else {
		throw ConstructionError{
			"Misplaced operator"
		};
	}
}

static LogicPtr construct(const TokenSegment& segment, PreIndexType preIndex) {

	/* Token Segment Validation */

	if (!segment.nonEmpty()) {
		throw ConstructionError{
			"Missing logical part"
		};
	}

	// A symbol is createed when only one token is in the segment
	if (segment.size() == 1) {
		return createSymbol(segment.firstToken());
	}

	// It is already confirmed that the size of the token segment is at least 2
	if (validateParens(segment)) {
		return construct(segment.subSegment(segment.getBegin() + 1, segment.getEnd() - 1), -1);
	}

	bool found;

	switch (preIndex) {
	case -1: {
		std::array<LogicPtr, 2> result{ extractDouble(segment, TokenID::BIC, preBic, found) };
		if (found) {
			return std::make_shared<Bic>(result[0], result[1]);
		}
	}

	[[fallthrough]];
	
	case 0: {
		std::array<LogicPtr, 2> result{ extractDouble(segment, TokenID::IMP, preImp, found) };
		if (found) {
			return std::make_shared<Imp>(result[0], result[1]);
		}
	}
	
	[[fallthrough]];

	case 1: {
		std::vector<LogicPtr> result{ extractMulti(segment, TokenID::OR, preOr, found) };
		if (found) {
			return std::make_shared<Or>(result);
		}
	}
		  
	[[fallthrough]];

	case 2: {
		std::vector<LogicPtr> result{ extractMulti(segment, TokenID::AND, preAnd, found) };
		if (found) {
			return std::make_shared<And>(result);
		}
	}

	[[fallthrough]];

	case 3: {
		LogicPtr result{ extractSingle(segment, TokenID::NOT, preNot, found) };
		if (found) {
			return std::make_shared<Not>(result);
		}
	}

	[[fallthrough]];

	default:
		throw ConstructionError{
			"Missing operator"
		};
	}
}

LogicPtr parse(std::string_view str) {
	return construct(tokenize(str));
}