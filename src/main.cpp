#include "logic.hpp"
#include "parse.hpp"
#include <iostream>
using namespace std;

static LogicPtr makeAnd(std::initializer_list<LogicPtr> conjuncts) {
	return make_shared<And>(conjuncts);
}
static LogicPtr makeOr(std::initializer_list<LogicPtr> conjuncts) {
	return make_shared<Or>(conjuncts);
}
static LogicPtr makeBic(std::initializer_list<LogicPtr> conjuncts) {
	return make_shared<Bic>(conjuncts);
}

static LogicPtr makeSym(std::string name) {
	return make_shared<Symbol>(name);
}
static LogicPtr makeNot(LogicPtr operand) {
	return make_shared<Not>(operand);
}

static LogicPtr makeImp(LogicPtr operand1, LogicPtr operand2) {
	return make_shared<Imp>(operand1, operand2);
}

static void display(const LogicPtr& statement, const Model& model) {
	cout << statement->repr() << " : ";
	cout << boolalpha << statement->eval(model) << endl;
}

int main() {
	/*Model model{ {"A", true}, {"B", false} };
	LogicPtr A{ make_shared<Symbol>("A") };
	LogicPtr B{ make_shared<Symbol>("B") };
	LogicPtr statement1{
		makeAnd({
			makeOr({A, B}),
			makeImp(A, B)
		})
	};

	LogicPtr statement2{
		makeBic({
			makeNot(A), B
		})
	};

	display(statement1, model);
	display(statement2, model);*/
}
