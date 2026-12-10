
#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

int main() {
    int n;
    double a, b, h;

    cout << "Enter n (n >= 4): ";
    cin >> n;

    if (n < 4) {
        cout << "Error: n must be >= 4" << endl;
        return 0;
    }

    cout << "Enter intervval a and b: ";
    cin >> a >> b;

    cout << "Enter step h: ";
    cin >> h;

    if (a >= b || h <= 0) {
        cout << "Invalid interval or step!" << endl;
        return 0;
    }

    ofstream file("results.txt");

    if (!file.is_open()) {
        cout << "Cannot open file!" << endl;
        return 0;
    }

    cout << fixed << setprecision(2);
    file << fixed << setprecision(2);

    cout << "\n      x          y\n";
    cout << "----------------------\n";

    for (double x = a; x < b; x += h) {
        double y = 0;

        if (x < 7) {
            for (int i = 2; i <= n - 2; i++) {
                y += (x - i) * (x - i);
            }
        } else {
            y = x + 7;
        }

        cout << setw(10) << x << setw(10) << y << endl;

        file << "x = " << x << "   y = " << y << endl;
    }

    file.close();

    cout << "\nResults saved to results.txt" << endl;

    return 0;
}
