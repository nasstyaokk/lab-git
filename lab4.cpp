#include <iostream>
#include <string>
#include <sstream>
#include <cmath>
#include <climits>
#include <vector>   
#include <fstream>   
#include <iomanip>  
#include <cstdio>    
using namespace std;

const int MAX_POINTS = 100000; 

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


void checkValidInterval(double x0, double x1, double h) {
    if (h <= 0 || x0 > x1) {
        throw "Incorrect interval";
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


double parseDouble(const string& s) {
    checkValidInput(isValidNumber(s));
    return stod(s);
}


int parseInt(const string& s) {
    double v = parseDouble(s);
    checkValidInput(v == floor(v) && v >= INT_MIN && v <= INT_MAX);
    return static_cast<int>(v);
}


struct Row {
    double x;
    double y;
};


vector<Row> calculateTable(int n, double x0, double x1, double h) {
    checkValidParams(n);
    checkValidInterval(x0, x1, h);

    double count = floor((x1 - x0) / h + 1e-9) + 1;
    if (count > MAX_POINTS) {
        throw "Too many points";
    }

    vector<Row> rows;
    for (int k = 0; k < static_cast<int>(count); k++) {
        double x = x0 + k * h; 
        rows.push_back({ x, calculate(n, x) });
    }
    return rows;
}


void writeTable(ostream& out, int n, const vector<Row>& rows) {
    out << "n = " << n << "\n";
    out << setw(15) << "x" << setw(25) << "y" << "\n";
    for (const Row& r : rows) {
        out << setw(15) << r.x << setw(25) << r.y << "\n";
    }
}


void readFromFile(const string& filename, int& n, double& x0, double& x1, double& h) {
    ifstream in(filename);
    if (!in.is_open()) {
        throw "Cannot open input file";
    }
    string sn, sx0, sx1, sh;
    if (!(in >> sn >> sx0 >> sx1 >> sh)) {
        throw "Incorrect input file format";
    }
    n = parseInt(sn);
    x0 = parseDouble(sx0);
    x1 = parseDouble(sx1);
    h = parseDouble(sh);
}

void writeToFile(const string& filename, int n, const vector<Row>& rows) {
    ofstream out(filename);
    if (!out.is_open()) {
        throw "Cannot open output file";
    }
    writeTable(out, n, rows);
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


bool tableThrows(int n, double x0, double x1, double h) {
    try {
        calculateTable(n, x0, x1, h);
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

   
    vector<Row> t = calculateTable(2, -1, 1, 1);
    check("Test 20 calculateTable(2,-1,1,1) - 3 rows", t.size() == 3);
    check("Test 21 table values y = 1, 2, 8",
          t.size() == 3 && eq(t[0].y, 1) && eq(t[1].y, 2) && eq(t[2].y, 8));
    check("Test 22 calculateTable(2,0,1,0.1) - 11 rows", calculateTable(2, 0, 1, 0.1).size() == 11);
    check("Test 23 calculateTable(2,3,3,1) - 1 row", calculateTable(2, 3, 3, 1).size() == 1);
    check("Test 24 h = 0 - exception", tableThrows(2, 0, 1, 0));
    check("Test 25 h < 0 - exception", tableThrows(2, 0, 1, -1));
    check("Test 26 x0 > x1 - exception", tableThrows(2, 5, 1, 1));
    check("Test 27 n = 1 - exception", tableThrows(1, 0, 1, 1));
    check("Test 28 too many points - exception", tableThrows(2, 0, 1e9, 1));

    {
        ofstream f("test_input.txt");
        f << "2 0 1 0.5\n";
    }
    int n = 0; double a = 0, b = 0, h = 0;
    bool ok = true;
    try { readFromFile("test_input.txt", n, a, b, h); }
    catch (...) { ok = false; }
    check("Test 29 readFromFile reads n, x0, x1, h",
          ok && n == 2 && eq(a, 0) && eq(b, 1) && eq(h, 0.5));
    remove("test_input.txt");

    bool noFile = false;
    try { readFromFile("no_such_file.txt", n, a, b, h); }
    catch (...) { noFile = true; }
    check("Test 30 missing input file - exception", noFile);

    {
        ofstream f("test_bad.txt");
        f << "2 abc 1 0.5\n";
    }
    bool badFmt = false;
    try { readFromFile("test_bad.txt", n, a, b, h); }
    catch (...) { badFmt = true; }
    check("Test 31 bad data in file - exception", badFmt);
    remove("test_bad.txt");

    cout << "\nTests passed: " << passed << endl;
    cout << "Tests failed: " << failed << endl;
}


string readToken(const string& prompt) {
    string s;
    cout << prompt;
    cin >> s;
    return s;
}

int main(int argc, char* argv[]) {

    if (argc > 1 && string(argv[1]) == "--test") {
        runTests();
        return failed == 0 ? 0 : 1;
    }

    int n;
    double x0, x1, h;

    try {
        
        string mode = readToken("Input source (1 - console, 2 - file input.txt): ");

        if (mode == "1") {
            n = parseInt(readToken("Input n (n >= 2): "));
            checkValidParams(n);
            x0 = parseDouble(readToken("Input x start: "));
            x1 = parseDouble(readToken("Input x end: "));
            h = parseDouble(readToken("Input step h (h > 0): "));
        }
        else if (mode == "2") {
            readFromFile("input.txt", n, x0, x1, h);
        }
        else {
            throw "Incorrect input";
        }

        vector<Row> rows = calculateTable(n, x0, x1, h);

        cout << "\n";
        writeTable(cout, n, rows);

   
        writeToFile("output.txt", n, rows);
        cout << "\nResults saved to output.txt\n";
    }
    catch (const char* error) {
        cout << "Error: " << error << endl;
        return 1;
    }

    return 0;
}