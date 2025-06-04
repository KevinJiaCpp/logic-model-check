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
static LogicPtr makeBic(LogicPtr operand1, LogicPtr operand2) {
	return make_shared<Bic>(operand1, operand2);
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
	try {
		cout << boolalpha << statement->eval(model) << endl;
	}
	catch (const SymbolNotFound& except) {
		cerr << except.what() << endl;
	}
}

LogicPtr parse(std::string_view);

int main() {
	string str;
	cout << ">>> ";
	getline(cin, str);

	Model model{
		{"A", true},
		{"B", false},
		{"C", true},
	};

	try {
		LogicPtr statement{ parse(str) };
		display(statement, model);
	}
	catch (const ParseError& parsingExcept) {
		cerr << parsingExcept.what() << endl;
	}
}
