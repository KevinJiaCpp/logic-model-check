#include "logic.hpp"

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