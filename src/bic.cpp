#include "logic.hpp"

bool Bic::eval(const Model& model) const {
	bool temp{ getSublogics()[0]->eval(model) };
	for (std::size_t i{ 1 }; i < getSublogics().size(); i++) {
		if (!(getSublogics()[i]->eval(model) == temp)) {
			return false;
		}
	}

	return true;
}

std::string Bic::repr(PreIndexType preIndex) const {
	std::string str{ getSublogics()[0]->repr(getPre()) };
	for (std::size_t i{ 1 }; i < getSublogics().size(); i++) {
		str += " " + opBic + " " + getSublogics()[i]->repr(getPre());
	}

	return parenthesize(str, preIndex);
}