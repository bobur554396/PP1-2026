#include <iostream>

using namespace std;

void printNto1(int n) {
    if (n == 0) return;        // base case
    cout << n << " ";          // print on the way in (winding)
    printNto1(n - 1);
}

int main() {
    int n;
    cin >> n;
    printNto1(n);
    cout << endl;
    return 0;
}