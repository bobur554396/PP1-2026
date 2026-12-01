#include <iostream>

using namespace std;

/*
1) 123 => 3 + sumOfDigits(12) => 3 + 3 = 6
2) 12 => 2 + sumOfDigits(1) => 2 + 1 = 3
3) 1 => 1 + sumOfDigits(0) => 1 + 0 = 1
4) 0 => base case, return 0
*/

int sumOfDigits(int n) {
    if(n == 0) return 0;              // base case
    return (n % 10) + sumOfDigits(n / 10);
}

int main() {
    // 123 = 1 + 2 + 3 = 6
    int n;
    cin >> n;
    cout << sumOfDigits(n) << endl;
    return 0;
}