# Lecture 11: Recursion - Notes

## Topics

- [ ] 1. What is recursion, base case and recursive case, the queue analogy
- [ ] 1. Winding and unwinding, the factorial trace on the board
- [ ] 2. Base case, and why every call must move towards it
- [ ] 3. Stack frames, stack overflow, the 10,000 depth rule of thumb
- [ ] 4.1 Print 1 to N
- [ ] 4.2 Print N to 1, the same code with the `cout` moved
- [ ] 4.3 Factorial, `long long`, the 20! limit
- [ ] 4.4 Sum of digits
- [ ] 4.5 Power, including a negative exponent
- [ ] 4.6 Fibonacci, and why it is exponentially slow
- [ ] 4.7 Minimum in an array, shrinking from the left with `arr + 1`
- [ ] 4.8 Maximum in an array, shrinking from the right
- [ ] 4.9 Binary form of a number, and the zero case
- [ ] 5. Recursion versus iteration, the two factorials side by side
- [ ] 6. Summary table
- [ ] 7. Best practices
- [ ] 8. Course overview, which week covers what
- [ ] Q/A and exam questions
- [ ] Appendix A as lab and self-study material (binary search, memoisation, backtracking, gcd)

## Mistakes to show

- [ ] `void bad() { bad(); }`, no base case
- [ ] `return n * factorial(n);`, the argument never shrinks
- [ ] `if (n = 0)` instead of `if (n == 0)`
- [ ] `cout` before the recursive call when it should be after, output reversed
- [ ] `findMin(arr, 0)`, the base case is skipped
- [ ] `printBinary(0)`, prints nothing at all
- [ ] `int` instead of `long long` for `factorial(20)` or `fib(50)`
- [ ] `fib(45)` with the naive version, let it hang on screen
- [ ] Memo marker `0` instead of `-1`, breaks on `fib(0)`
- [ ] Missing the second `swap` in the permutation backtracking
- [ ] `bsearch(a, lo, mid, x)` instead of `mid - 1`, the range stops shrinking

## Questions to close with

- [ ] What two parts must every recursive function have?
- [ ] What happens without a base case, and what happens with one that is never reached?
- [ ] What is a stack frame, and what is a stack overflow?
- [ ] Trace `factorial(4)`: name the calls winding up and the values unwinding.
- [ ] 4.1 and 4.2 differ in one line. Which one, and why does the output reverse?
- [ ] Why is the naive `fib` slow, and what are two ways to fix it?
- [ ] In `findMin`, what does `arr + 1` mean, and what is the base case?
- [ ] Why does `printBinary` print the bits in the right order?
- [ ] Give one problem where recursion is clearer, and one where a loop is better.
- [ ] Why must the memo marker not be 0 for Fibonacci?
- [ ] In backtracking, what is the second `swap` for?
- [ ] How many calls does binary search need for a million elements, and why?
