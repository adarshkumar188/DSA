class Solution {
private:
    // Iterative Euclidean algorithm
    long long gcd(long long a, long long b) {
        while (b != 0) {
            long long rem = a % b;
            a = b;
            b = rem;
        }
        return a;
    }
    // Divide before multiplying to avoid overflow
    long long lcm(long long a, long long b) {
        return (a / gcd(a, b)) * b;
    }
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        // Common multiples, computed once
        long long lcmAB = lcm(a, b);
        long long lcmBC = lcm(b, c);
        long long lcmAC = lcm(a, c);
        long long lcmABC = lcm(lcmAB, c);

        // The answer is guaranteed to lie in [1, 2 * 10^9]
        long long low = 1, high = 2000000000LL;
        // Find the smallest value having at least n ugly numbers up to it
        while (low < high) {
            long long mid = low + (high - low) / 2;
            // Inclusion-exclusion count of ugly numbers <= mid
            long long cnt = (mid / a + mid / b + mid / c)
                          - (mid / lcmAB + mid / lcmBC + mid / lcmAC)
                          + mid / lcmABC;
            if (cnt < n) low = mid + 1;  // Too few: go right
            else high = mid;             // Enough: keep mid, go left
        }
        return (int) low;
    }
}; 