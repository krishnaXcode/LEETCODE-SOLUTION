class Solution {
private:
    long long gcd(long long a, long long b) {
        return b == 0 ? a : gcd(b, a % b);
    }
    
    long long lcm(long long a, long long b) {
        return (a / gcd(a, b)) * b;
    }

public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long ab = lcm(a, b);
        long long bc = lcm(b, c);
        long long ac = lcm(a, c);
        long long abc = lcm(ab, c);
        
        long long low = 1, high = 2e9; // Constraints guarantee result <= 2 * 10^9
        
        while (low < high) {
            long long mid = low + (high - low) / 2;
            
            // Inclusion-Exclusion count of ugly numbers <= mid
            long long count = (mid / a) + (mid / b) + (mid / c)
                            - (mid / ab) - (mid / bc) - (mid / ac)
                            + (mid / abc);
                            
            if (count < n) {
                low = mid + 1;
            } else {
                high = mid;
            }
        }
        
        return static_cast<int>(low);
    }
};