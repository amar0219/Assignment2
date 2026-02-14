#include "Bigint.h"
#include <iostream>
using namespace std;
int main() {
    string num1, num2;
    cout << "Enter first big integer: ";
    cin >> num1;
    cout << "Enter second big integer: ";
    cin >> num2;

    BigInt1024 a(num1);
    BigInt1024 b(num2);

    a.print();

    cout << "a + b = ";
    (a + b).print();

    cout << "a - b = ";
    (a - b).print();

    cout << "a / b = ";
    (a / b).print();

    cout << "a * b = ";
    (a * b).print();

    cout << "a % b = ";
    (a % b).print();

    cout << "compare a and b: " << a.compareAbs(b) << endl;
    return 0;
}