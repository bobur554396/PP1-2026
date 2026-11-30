# Lecture 11: Recursion

## 1. What is Recursion?

**Recursion** is a programming technique where a function calls itself to solve a smaller
version of the same problem.

- A function solves a problem by breaking it down into smaller subproblems.
- Each recursive call works on a simpler input.
- Eventually it reaches a simple case that can be solved directly.

**Two Essential Parts**:

1. **Base Case** stops the recursion. Without it you get infinite recursion.
2. **Recursive Case** calls the function itself with a smaller input.

Imagine standing in a long queue and wanting to know your position. You cannot see the front,
so you ask the person ahead of you. They do not know either, so they ask the person ahead of
them, and so on, until the question reaches the first person, who answers "I am number 1".
That answer travels back: "then I am 2", "then I am 3", until it reaches you. Each person
solved a smaller version of the same problem, and the front of the queue was the stopping
point.

### Visual Example: Factorial
```
5! = 5 * 4!
4! = 4 * 3!
3! = 3 * 2!
2! = 2 * 1!
1! = 1      <- base case
```

The calls go **up** (winding), then the answers come back **down** (unwinding). Nothing is
multiplied until the base case is reached.

![Call stack for factorial(5): five frames wind up, then the values unwind back](images/factorial-call-stack.svg)

The editable source is `images/factorial-call-stack.drawio`. Open it at
[app.diagrams.net](https://app.diagrams.net) (File, Open From, Device) to change it, then
export a new SVG over `images/factorial-call-stack.svg`.

---

## 2. Base Case

The **base case** is the condition that stops recursion.

```cpp
void bad() {
    bad();  // no base case: infinite recursion, then stack overflow
}
```

A base case alone is not enough: every recursive call must also move **towards** it. A classic
bug is `return n * factorial(n);`, where the argument never shrinks, so the base case is never
reached even though it exists.

---

## 3. Stack Overflow

Every function call takes a slice of memory called a **stack frame**, which holds its
parameters and local variables. A recursive call does not replace the current frame, it stacks
a new one on top, and the frames unwind only when the base case returns. Too many frames
exhaust the stack and the program crashes with a **stack overflow**.

```cpp
// crashes for large n: the depth of the recursion is n itself
long long sumTo(int n) {
    if (n <= 0) return 0;
    return n + sumTo(n - 1);
}
// sumTo(1000000) -> crash
```

Two situations cause it:

1. a missing or unreachable base case (infinite recursion), and
2. a genuinely huge recursion depth.

As a rule of thumb, a depth beyond roughly 10,000 levels is risky. If the depth of a problem
can reach that, solve it with a loop instead.

---

## 4. Recursion Examples

### 4.1 Print Numbers from 1 to N
```cpp
#include <iostream>

using namespace std;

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
```

**Input**
```
5
```
**Output**
```
1 2 3 4 5
```

### 4.2 Print Numbers from N to 1
```cpp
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
```

**Input**
```
5
```
**Output**
```
5 4 3 2 1
```

Compare 4.1 and 4.2: the code differs only in **where** the `cout` sits relative to the
recursive call, and that one choice reverses the output. Decide this deliberately rather than
by trial and error.

### 4.3 Factorial
```cpp
#include <iostream>

using namespace std;

long long factorial(int n) {
    if (n == 0 || n == 1) return 1;    // base case
    return n * factorial(n - 1);
}

int main() {
    int n;
    cin >> n;
    cout << factorial(n) << endl;
    return 0;
}
```

**Input**
```
5
```
**Output**
```
120
```

The result needs `long long`: 20! is the largest factorial that fits, and `factorial(21)`
silently overflows, as in Lecture 7.

### 4.4 Sum of Digits
```cpp
#include <iostream>

using namespace std;

int sumOfDigits(int n) {
    if (n == 0) return 0;              // base case
    return (n % 10) + sumOfDigits(n / 10);
}

int main() {
    int n;
    cin >> n;
    cout << sumOfDigits(n) << endl;
    return 0;
}
```

**Input**
```
1234
```
**Output**
```
10
```

`n % 10` is the last digit and `n / 10` is everything before it, so the number loses one digit
per call. Note that `sumOfDigits(0)` returns 0, which is correct here.

### 4.5 Power (a^b)
```cpp
#include <iostream>

using namespace std;

double power(double a, int b) {
    if (b == 0) return 1;              // base case
    if (b < 0) return 1.0 / power(a, -b);
    return a * power(a, b - 1);
}

int main() {
    double a;
    int b;
    cin >> a >> b;
    cout << power(a, b) << endl;
    return 0;
}
```

**Input**
```
2 10
```
**Output**
```
1024
```

The same function written with a loop in Lecture 7. Here the negative exponent is handled by
one extra line instead of a flag.

### 4.6 Fibonacci
```cpp
#include <iostream>

using namespace std;

int fib(int n) {
    if (n <= 1) return n;              // base case: fib(0) = 0, fib(1) = 1
    return fib(n - 1) + fib(n - 2);
}

int main() {
    int n;
    cin >> n;
    cout << fib(n) << endl;
    return 0;
}
```

**Input**
```
8
```
**Output**
```
21
```

Two recursive calls instead of one, which makes this version **exponentially** slow:
`fib(5)` calls `fib(3)` twice, `fib(4)` calls it again, and the same values are recomputed over
and over. `fib(40)` already takes seconds, and `fib(50)` is hopeless. Appendix A.2 shows the
fix.

### 4.7 Find Minimum in an Array
```cpp
#include <iostream>

using namespace std;

int findMin(int arr[], int size) {
    if (size == 1) return arr[0];      // base case: one element is its own minimum
    int minRest = findMin(arr + 1, size - 1);
    return (arr[0] < minRest) ? arr[0] : minRest;
}

int main() {
    int n;
    cin >> n;

    int arr[100];
    for (int i = 0; i < n; i++) cin >> arr[i];

    cout << findMin(arr, n) << endl;
    return 0;
}
```

**Input**
```
5
5 2 8 1 9
```
**Output**
```
1
```

The minimum of the whole array is the smaller of "the first element" and "the minimum of
everything after it". `arr + 1` is the address of the second element, the pointer arithmetic
from Lecture 10, so each call sees a shorter array.

This function requires `size >= 1`: with `size == 0` the base case is skipped and the recursion
runs away. State such a precondition, or test for it.

### 4.8 Find Maximum in an Array
```cpp
#include <iostream>

using namespace std;

int findMax(int arr[], int n) {
    if (n == 1) return arr[0];         // base case
    int maxRest = findMax(arr, n - 1);
    return (arr[n - 1] > maxRest) ? arr[n - 1] : maxRest;
}

int main() {
    int n;
    cin >> n;

    int arr[100];
    for (int i = 0; i < n; i++) cin >> arr[i];

    cout << findMax(arr, n) << endl;
    return 0;
}
```

**Input**
```
5
3 7 2 9 1
```
**Output**
```
9
```

The mirror image of 4.7: this one shrinks the array from the **right**, leaving the start where
it is, so it needs no pointer arithmetic. Either direction works.

### 4.9 Print the Binary Form of a Number
```cpp
#include <iostream>

using namespace std;

void printBinary(int n) {
    if (n == 0) return;                // base case
    printBinary(n / 2);                // higher bits first
    cout << (n % 2);                   // then this bit, on the way back
}

int main() {
    int n;
    cin >> n;

    if (n == 0) {
        cout << 0;                     // the recursion alone prints nothing for 0
    } else {
        printBinary(n);
    }
    cout << endl;
    return 0;
}
```

**Input**
```
13
```
**Output**
```
1101
```

The remainders `n % 2` come out from the last bit to the first, so printing **after** the
recursive call reverses them back into the right order. This is the same job the stack did in
Lecture 9, done by the call stack itself.

Note the `n == 0` branch in `main`: with no digits to print, the recursion produces an empty
line, so zero is handled separately.

---

## 5. Recursion vs Iteration

| Feature             | Recursion                          | Iteration                     |
|---------------------|------------------------------------|-------------------------------|
| Code                | cleaner for naturally recursive problems | sometimes longer        |
| Memory              | one stack frame per call           | usually constant              |
| Speed               | slower (function call overhead)    | faster                        |
| Stack overflow risk | yes                                | no                            |
| Best for            | trees, divide and conquer, backtracking | simple repetition        |

The same computation, both ways:

```cpp
#include <iostream>

using namespace std;

long long factRec(int n) {             // recursive
    if (n <= 1) return 1;
    return n * factRec(n - 1);
}

long long factIter(int n) {            // iterative
    long long result = 1;
    for (int i = 2; i <= n; i++) result *= i;
    return result;
}

int main() {
    cout << factRec(5) << " " << factIter(5) << endl;
    return 0;
}
```

**Output**
```
120 120
```

The recursive version mirrors the mathematical definition; the iterative one uses no extra
stack frames and is a little faster. Both are correct. Anything recursion can do, a loop can
do too.

---

## 6. Summary Table

| Problem               | Base Case           | Recursive Step                   |
|-----------------------|---------------------|----------------------------------|
| Factorial             | n == 0 or 1         | n * fact(n-1)                    |
| Fibonacci             | n <= 1              | fib(n-1) + fib(n-2)              |
| Print 1 to N          | n == 0              | print(n-1), then print n         |
| Print N to 1          | n == 0              | print n, then print(n-1)         |
| Sum of digits         | n == 0              | (n%10) + sum(n/10)               |
| Power                 | b == 0              | a * power(a, b-1)                |
| Minimum in array      | size == 1           | compare arr[0] with min of rest  |
| Binary                | n == 0              | printBinary(n/2), then the bit   |

---

## 7. Best Practices
- Always define a **base case**, and make sure every call moves towards it.
- Decide deliberately whether work happens **before** the recursive call (winding) or **after**
  it (unwinding).
- Use `long long` where the result can grow fast.
- Avoid recursion when the depth can reach tens of thousands; use a loop.
- Never recompute the same subproblem: memoise it or rewrite it iteratively.
- Recursion is at its best where the problem is naturally defined in terms of itself.

---

## 8. Course Overview

This is the last lecture, so here is the whole course in one table. Use it to find the lecture
notes you need when you revise.

| # | Topic | Folder | Keywords |
|---|-------|--------|----------|
| 1 | Introduction to C++ | week1 | compiler, `main`, variables, `cin`, `cout` |
| 2 | Operators, conditionals, loops | week2 | `if`, `switch`, `for`, `while`, `break` |
| 3 | Numeric systems and bits | week3 | binary, hex, `&`, `|`, `^`, `<<`, `>>` |
| 4 | One-dimensional arrays | week5 | `MAXN`, indices from 0, linear search, `freopen` |
| 5 | Two-dimensional arrays | week6 | nested loops, `a[i][j]`, matrices |
| 6 | Strings | week8 | `string`, `find`, `substr`, `getline`, `stringstream` |
| 7 | Functions | week9 | declaration, parameters, by value and by reference |
| 8 | STL part 1 | week10 | `vector`, `set`, `map`, iterators, `sort` |
| 9 | STL part 2 | week12 | `stack`, `queue`, `deque` |
| 10 | Struct and pointers | week13 | members, constructor, `&x`, `*p`, `->`, headers |
| 11 | Recursion | week14 | base case, call stack, divide and conquer |

Things that come back in almost every lecture, and in the final exam:

- Indices start at 0, and a loop over `n` elements ends at `n - 1`.
- `size()` is unsigned: copy it into an `int` before comparing.
- Read from standard input and print only the answer. No prompts in judge solutions, and no
  `freopen` left in the file.
- Integer division truncates, and `int` overflows silently.
- Compile with `-std=c++11` when you use `auto`, range-based `for` or brace lists.

---

# Appendix A. Additional Material

Not covered in the lecture. Lab 11 uses all three.

## A.1 Divide and Conquer: Recursive Binary Search
```cpp
#include <iostream>

using namespace std;

int bsearch(int a[], int lo, int hi, int x) {
    if (lo > hi) return -1;                              // nothing left to search
    int mid = (lo + hi) / 2;
    if (a[mid] == x) return mid;                         // found it
    if (a[mid] > x) return bsearch(a, lo, mid - 1, x);   // search the left half
    return bsearch(a, mid + 1, hi, x);                   // search the right half
}

int main() {
    int n;
    cin >> n;

    int a[100];
    for (int i = 0; i < n; i++) cin >> a[i];

    int x;
    cin >> x;
    cout << bsearch(a, 0, n - 1, x) << endl;
    return 0;
}
```

**Input**
```
5
1 2 3 4 5
3
```
**Output**
```
2
```

Every recursive function so far shrank the input by **one** element per call. Binary search
throws away **half** the range each time, so it needs about `log2(n)` calls: around 20 for a
million elements, against up to a million for a linear search. The array must be **sorted**.

Watch the bounds: when `a[mid] > x` the recursion goes to `mid - 1`, not `mid`, because `mid`
has already been ruled out. Passing `mid` gives a range that never shrinks and the program
hangs.

## A.2 Memoisation: Remembering Past Answers
```cpp
#include <iostream>

using namespace std;

const int MAXN = 100;
long long memo[MAXN];

long long fib(int n) {
    if (n <= 1) return n;
    if (memo[n] != -1) return memo[n];       // already computed
    memo[n] = fib(n - 1) + fib(n - 2);       // compute once, then remember
    return memo[n];
}

int main() {
    for (int i = 0; i < MAXN; i++) memo[i] = -1;   // -1 means "not computed yet"

    int n;
    cin >> n;
    cout << fib(n) << endl;
    return 0;
}
```

**Input**
```
50
```
**Output**
```
12586269025
```

The naive `fib` of 4.6 cannot finish `fib(50)`; this one answers instantly, because each value
is computed once and read from the table afterwards.

The marker matters: `memo[n] == 0` would be wrong, since 0 is a legitimate Fibonacci value and
the function could not tell "not computed" from "computed, and the answer is 0". Use a value
the answer can never take, here `-1`. Note also the `long long`: `fib(50)` does not fit in an
`int`.

## A.3 Backtracking: Generating Permutations
```cpp
#include <iostream>
#include <vector>

using namespace std;

void permute(vector<int> &v, int i) {
    if (i == (int)v.size()) {                // a complete arrangement
        for (int x : v) cout << x << " ";
        cout << endl;
        return;
    }
    for (int j = i; j < (int)v.size(); j++) {
        swap(v[i], v[j]);                    // make a choice
        permute(v, i + 1);                   // explore it
        swap(v[i], v[j]);                    // undo the choice
    }
}

int main() {
    vector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);

    permute(v, 0);
    return 0;
}
```

**Output**
```
1 2 3
1 3 2
2 1 3
2 3 1
3 2 1
3 1 2
```

**Backtracking** is the pattern "try a choice, recurse, undo it". The second `swap` is what
makes it backtracking rather than plain recursion: without it, later branches would explore an
array left in the wrong state, and the output would be wrong. Undo exactly what you did,
immediately after the recursive call returns.

## A.4 Euclid's Algorithm for the GCD
```cpp
#include <iostream>

using namespace std;

int gcd(int a, int b) {
    if (b == 0) return a;        // base case
    return gcd(b, a % b);
}

int main() {
    int a, b;
    cin >> a >> b;
    cout << gcd(a, b) << endl;
    return 0;
}
```

**Input**
```
48 18
```
**Output**
```
6
```

Two lines of code for a 2300-year-old algorithm. The remainder shrinks fast, so even for huge
numbers the depth stays small: this is a recursion that is safe to use as is.
