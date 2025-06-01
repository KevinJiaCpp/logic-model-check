#pragma once

#include <string>
#include <vector>
#include <set>
#include <unordered_map>
#include <memory>
#include <utility>
#include <stdexcept>

class Logic;
class Symbol;
class And;
class Or;
class Not;
class Imp;
class Bic;

using LogicPtr = std::shared_ptr<Logic>;
using Model = std::unordered_map<std::string, bool>;
using PreIndexType = unsigned short;

enum class LogicID {
	Symbol,
	And,
	Or,
	Not,
	Imp,
	Bic
};

inline constexpr PreIndexType preSym{ 5 };
inline constexpr PreIndexType preAnd{ 3 };
inline constexpr PreIndexType preOr{ 2 };
inline constexpr PreIndexType preNot{ 4 };
inline constexpr PreIndexType preImp{ 1 };
inline constexpr PreIndexType preBic{ 0 };

inline std::string opAnd{ "&&" };
inline std::string opOr{ "||" };
inline std::string opNot{ "!" };
inline std::string opImp{ "->" };
inline std::string opBic{ "<->" };

class SymbolNotFound : std::invalid_argument {
public:
	SymbolNotFound(const std::string& name) :
		std::invalid_argument{ "Symbol " + name + " is not defined in the model." }
	{}
};

class EmptyLogic : std::invalid_argument {
public:
	EmptyLogic() :
		std::invalid_argument{ "Empty logic is not allowed."}
	{}
};

class Logic {
private:
	LogicID id;
	PreIndexType precedence;

	std::vector<LogicPtr> sublogics;
	std::set<std::string> relSymbols;
protected:
	std::string parenthesize(std::string, PreIndexType) const;
public:
	Logic(LogicID, PreIndexType, const std::vector<LogicPtr>& = {}, std::set<std::string> = {});

	virtual bool eval(const Model& model) const = 0;
	virtual std::string repr(PreIndexType preIndex = 0) const = 0;
	inline LogicID getID() const { return id;  }
	inline PreIndexType getPre() const { return precedence; }

	inline std::vector<LogicPtr> getSublogics() const { return sublogics; }
	inline std::set<std::string> getRelSymbols() const { return relSymbols; }
};

class Symbol : public Logic {
private:
	std::string name;
public:
	Symbol(std::string name) :
		Logic{ LogicID::Symbol, preSym, {}, {name} },
		name{ name }
	{
	}

	inline bool eval(const Model& model) const override {
		try {
			return model.at(name);
		}
		catch (const std::out_of_range&) {
			throw SymbolNotFound{ name };
		}
	}
	inline std::string repr(PreIndexType preIndex = 0) const override { return name; }
};

class And : public Logic {
public:
	And(std::initializer_list<LogicPtr> conjuncts) :
		Logic{ LogicID::And, preAnd, conjuncts }
	{
		if (getSublogics().size() == 0) {
			throw EmptyLogic{};
		}
	}

	bool eval(const Model& model) const override;
	std::string repr(PreIndexType preIndex = 0) const override;
};

class Or : public Logic {
public:
	Or(std::initializer_list<LogicPtr> conjuncts) :
		Logic{ LogicID::Or, preOr, conjuncts }
	{
		if (getSublogics().size() == 0) {
			throw EmptyLogic{};
		}
	}

	bool eval(const Model& model) const override;
	std::string repr(PreIndexType preIndex = 0) const override;
};

class Not : public Logic {
public:
	Not(LogicPtr operand) :
		Logic{ LogicID::Not, preNot, {operand} }
	{
	}

	inline bool eval(const Model& model) const override { return !getSublogics()[0]->eval(model); }
	inline std::string repr(PreIndexType preIndex = 0) const override {
		return parenthesize(opNot + getSublogics()[0]->repr(getPre()), preIndex);
	}
};

class Imp : public Logic {
public:
	Imp(LogicPtr operand1, LogicPtr operand2) :
		Logic{ LogicID::Imp, preImp, {operand1, operand2} }
	{
	}

	inline bool eval(const Model& model) const override {
		return !getSublogics()[0]->eval(model) || getSublogics()[1]->eval(model);
	}
	inline std::string repr(PreIndexType preIndex = 0) const override {
		return parenthesize(
			getSublogics()[0]->repr(getPre()) + " " + opImp + " " + getSublogics()[1]->repr(getPre()), 
			preIndex
		);
	}
};

class Bic : public Logic {
public:
	Bic(std::initializer_list<LogicPtr> conjuncts) :
		Logic{ LogicID::Bic, preBic, conjuncts }
	{
		if (getSublogics().size() == 0) {
			throw EmptyLogic{};
		}
	}

	bool eval(const Model& model) const override;
	std::string repr(PreIndexType preIndex = 0) const override;
};