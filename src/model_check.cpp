#include <string>
#include <cassert>
#include <memory>
#include <algorithm>
#include <stdexcept>

#include "model_check.hpp"

static ModelResult merge(const ModelResult& result1, const ModelResult& result2) {
	return {
		result1.KB || result2.KB,
		result1.query || result2.query,
		result1.entailment && result2.entailment
	};
}

static ModelResult checkFor(
	const LogicPtr& KB, const LogicPtr& query, const LogicPtr& entailment,
	const std::vector<std::string>& SymbolList,
	const std::size_t index = 0,
	const Model& model = {}
)
{
	assert(index <= SymbolList.size());
	assert(index == model.size());

	if (index == SymbolList.size()) {
		return {
			KB->eval(model),
			query->eval(model),
			entailment->eval(model)
		};
	}

	Model model1{ model };
	Model model2{ model };

	model1.emplace(SymbolList[index], true);
	model2.emplace(SymbolList[index], false);

	return merge(
		checkFor(KB, query, entailment, SymbolList, index + 1, model1),
		checkFor(KB, query, entailment, SymbolList, index + 1, model2)
	);
}

ModelResult modelCheck(const LogicPtr& KB, const LogicPtr& query) {
	if (!std::includes(KB->getRelSymbols().begin(), KB->getRelSymbols().end(), query->getRelSymbols().begin(), query->getRelSymbols().end())) {
		throw std::invalid_argument{ "All the symbols the query is related to must also be included in the KB." };
	}
	return checkFor(KB, query, std::make_shared<Imp>(KB, query), { KB->getRelSymbols().begin(), KB->getRelSymbols().end() });
}