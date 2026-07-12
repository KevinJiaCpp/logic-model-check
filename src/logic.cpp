#include "logic.hpp"

Logic::Logic(LogicID id, PreIndexType preIndex, const std::vector<LogicPtr>& sublogics, std::set<std::string> addSymbols) :
	id{ id },
	precedence{ preIndex },
	sublogics{ sublogics },
	relSymbols{ addSymbols }
{
	for (const LogicPtr& sublogic : sublogics) {
		relSymbols.insert(sublogic->relSymbols.begin(), sublogic->relSymbols.end());
	}
}

std::string Logic::parenthesize(std::string str, PreIndexType preIndex) const {
	if (preIndex >= precedence) {
		str.insert(str.begin(), '(');
		str.push_back(')');
	}
	
	return str;
}

bool And::eval(const Model& model) const {
	for (const LogicPtr& conjunct : getSublogics()) {
		if (!conjunct->eval(model)) {
			return false;
		}
	}

	return true;
}

std::string And::repr(PreIndexType preIndex) const {
	std::string str{ getSublogics()[0]->repr(getPre()) };
	for (std::size_t i{ 1 }; i < getSublogics().size(); i++) {
		str += " " + opAnd + " " + getSublogics()[i]->repr(getPre());
	}

	return parenthesize(str, preIndex);
}

bool Or::eval(const Model& model) const {
	for (const LogicPtr& conjunct : getSublogics()) {
		if (conjunct->eval(model)) {
			return true;
		}
	}

	return false;
}

std::string Or::repr(PreIndexType preIndex) const {
	std::string str{ getSublogics()[0]->repr(getPre()) };
	for (std::size_t i{ 1 }; i < getSublogics().size(); i++) {
		str += " " + opOr + " " + getSublogics()[i]->repr(getPre());
	}

	return parenthesize(str, preIndex);
}