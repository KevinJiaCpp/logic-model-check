#include "logic.hpp"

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