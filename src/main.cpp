#include "logic.hpp"
#include <iostream>
using namespace std;

int main() {
	Model model{ {"A", true}, {"B", false} };
	Symbol A{ "A" };
	Symbol B{ "B" };
	cout << boolalpha << A.eval(model) << endl;
	cout << boolalpha << B.eval(model) << endl;
}