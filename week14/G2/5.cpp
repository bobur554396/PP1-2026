#include <iostream>

using namespace std;

/* 
sumOfDigits(123) = 3 + sumOfDigits(12)
sumOfDigits(12) = 2 + sumOfDigits(1)
sumOfDigits(1) = 1 + sumOfDigits(0)
sumOfDigits(0) = 0 -- base case
*/
int sumOfDigits(int n) {
    if (n == 0) return 0;              // base case
    return (n % 10) + sumOfDigits(n / 10);
}

int main() {
    // 123 = 1 + 2 + 3 = 6
    // 0 = 0
    int n;
    cin >> n;
    cout << sumOfDigits(n) << endl;
    return 0;
}