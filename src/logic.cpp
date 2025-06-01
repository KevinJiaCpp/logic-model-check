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