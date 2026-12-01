#include <iostream>

using namespace std;

/*
1) n = 3; print1toN(3) => stack(cout << 3 << " ";)
2) n = 2; print1toN(2) => stack(cout << 2 << " "; cout << 3 << " ";)
3) n = 1; print1toN(1) => stack(cout << 1 << " "; cout << 2 << " "; cout << 3 << " ";)
4) n = 0; print1toN(0) => return;
*/

void print1toN(int n) {
    if (n == 0) return;        // base case
    print1toN(n - 1);          // recursive call first
    cout << n << " ";          // print on the way back (unwinding)
}

int main() {
    int n;
    cin >> n;

    print1toN(n);

    cout << endl;
    return 0;
}