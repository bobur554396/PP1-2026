#include <iostream>

using namespace std;

long long factorial(int n) {
    if (n == 0 || n == 1) return 1;    // base case
    return n * factorial(n - 1);
}

int main() {
    int n;
    cin >> n;

    // int res = 1;
    // for(int i = 1; i <= n; i++)
    //     res = res * i;
    // cout << res << endl;

    cout << factorial(n) << endl;
    return 0;
}