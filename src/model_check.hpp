#pragma once

#include "logic.hpp"

struct ModelResult {
	bool KB;		// whether the knowledge base evaluates to true in at least one model
	bool query;		// whether the query evaluates to true in at least one model
	bool entailment;// whether the knowledge base entails the query
};

ModelResult modelCheck(const LogicPtr& KB, const LogicPtr& query);