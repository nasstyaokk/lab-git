#include <iostream>
#include <string>
#include <sstream>
#include <cmath>
#include <climits>
using namespace std;

void checkValidInput(bool valid) {
    if (!valid) {
        throw "Incorrect input";
    }
}

void checkValidParams(int n) {
    if (n < 2) {
        throw "wrong";
    }
}

double calculate(int n, double x) {
    checkValidParams(n);

    double y;

    if (x < 0) {
        y = 1;
        for (int j = 2; j <= n - 2; j++) {
            y *= (j + 1);
        }
    }
    else {
        y = 0;
        for (int i = 0; i <= n - 1; i++) {
            double p = 1;
            for (int j = 0; j <= n - 1; j++) {
                p *= (x + i + j * j);
            }
            y += p;
        }
    }

    return y;
}

bool isValidNumber(const string& input) {
    stringstream ss(input);
    double value;
    char extra;

    return (ss >> value) && !(ss >> extra);
}



int passed = 0;
int failed = 0;

void check(const string& name, bool ok) {
    if (ok) {
        cout << name << ": PASSED\n";
        passed++;
    }
    else {
        cout << name << ": FAILED\n";
        failed++;
    }
}

bool eq(double a, double b) {
    return fabs(a - b) < 1e-9;
}

bool paramsThrow(int n) {
    try {
        checkValidParams(n);
        return false;
    }
    catch (...) {
        return true;
    }
}

bool calculateThrows(int n, double x) {
    try {
        calculate(n, x);
        return false;
    }
    catch (...) {
        return true;
    }
}

void runTests() {
    cout << "\nUNIT TESTING\n\n";

    check("Test 1  calculate(2, -1) == 1", eq(calculate(2, -1), 1));
    check("Test 2  calculate(4, -5) == 3", eq(calculate(4, -5), 3));
    check("Test 3  calculate(5, -2) == 12", eq(calculate(5, -2), 12));
    check("Test 4  calculate(6, -1) == 60", eq(calculate(6, -1), 60));

    check("Test 5  calculate(2, 0) == 2", eq(calculate(2, 0), 2));
    check("Test 6  calculate(2, 1) == 8", eq(calculate(2, 1), 8));
    check("Test 7  calculate(3, 0) == 46", eq(calculate(3, 0), 46));

    check("Test 8  checkValidParams(2) - no exception", !paramsThrow(2));
    check("Test 9  checkValidParams(10) - no exception", !paramsThrow(10));
    check("Test 10 checkValidParams(1) - exception", paramsThrow(1));
    check("Test 11 checkValidParams(0) - exception", paramsThrow(0));
    check("Test 12 checkValidParams(-5) - exception", paramsThrow(-5));

    check("Test 13 calculate(1, 5) - exception", calculateThrows(1, 5));

    check("Test 14 isValidNumber(\"5\") == true", isValidNumber("5"));
    check("Test 15 isValidNumber(\"-2.5\") == true", isValidNumber("-2.5"));
    check("Test 16 isValidNumber(\"abc\") == false", !isValidNumber("abc"));
    check("Test 17 isValidNumber(\"12abc\") == false", !isValidNumber("12abc"));
    check("Test 18 isValidNumber(\"\") == false", !isValidNumber(""));
    check("Test 19 isValidNumber(\"3 4\") == false", !isValidNumber("3 4"));

    cout << "\nTests passed: " << passed << endl;
    cout << "Tests failed: " << failed << endl;
}

int main(int argc, char* argv[]) {

    if (argc > 1 && string(argv[1]) == "--test") {
        runTests();
        return failed == 0 ? 0 : 1;
    }

    string input;
    int n;
    double x;

    try {
        cout << "Input n (n >= 2): ";
        cin >> input;

        checkValidInput(isValidNumber(input));

        double nValue = stod(input);
        checkValidInput(nValue == floor(nValue) && nValue >= INT_MIN && nValue <= INT_MAX);

        n = static_cast<int>(nValue);
        checkValidParams(n);

        cout << "Input x: ";
        cin >> input;

        checkValidInput(isValidNumber(input));
        x = stod(input);

        double y = calculate(n, x);

        cout << "\nx = " << x << endl;
        cout << "y = " << y << endl;
    }
    catch (const char* error) {
        cout << "Error: " << error << endl;
        return 1;
    }

    return 0;
}