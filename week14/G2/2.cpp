#include <iostream>

using namespace std;


/*
1) n = 3; printNto1(3) => cout << 3 << " ";
2) n = 2; printNto1(2) => cout << 2 << " ";
3) n = 1; printNto1(1) => cout << 1 << " ";
4) n = 0; printNto1(0) => return;
*/

void printNto1(int n) {
    if (n == 0) return;        // base case
    cout << n << " ";          // print on the way in (winding)
    printNto1(n - 1);
}

int main() {
    int n;
    cin >> n;
    // for(int i = n; i >= 1; i--) {
    //     cout << i << " ";      // print on the way out (unwinding)
    // }
    printNto1(n);
    cout << endl;
    return 0;
}