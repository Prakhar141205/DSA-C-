
class Solution {
public:
    typedef long long ll;

    // Calculate LCM without allowing it to exceed the limit
    ll lcmCap(ll a, ll b, ll limit) {
        ll g = gcd(a, b);

        // Divide first to reduce the risk of overflow
        a /= g;

        if (a > limit / b) {
            return limit;
        }

        return a * b;
    }

    int nthUglyNumber(int n, int a, int b, int c) {

        ll l = 1, r = 2e9;
        ll limit = 2e9 + 1;

        // Calculate pairwise LCMs
        ll ab = lcmCap(a, b, limit);
        ll bc = lcmCap(b, c, limit);
        ll ac = lcmCap(a, c, limit);

        // Calculate LCM of all three numbers
        ll abc = lcmCap(ab, c, limit);

        while (l <= r) {

            ll m = l + (r - l) / 2;

            // Inclusion-Exclusion Principle
            ll cnt_m = (m / a) + (m / b) + (m / c)
                     - (m / ab) - (m / bc) - (m / ac)
                     + (m / abc);

            if (cnt_m >= n) {
                r = m - 1;
            }
            else {
                l = m + 1;
            }
        }

        return l;
    }
};


class Solution {
public:
    long long lcm(long long a, long long b) {
        return (a / gcd(a, b)) * b;
    }

    long long gcd(long long a, long long b) {
        return b == 0 ? a : gcd(b, a % b);
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        long long ab = lcm(a, b);
        long long bc = lcm(b, c);
        long long ac = lcm(a, c);
        long long abc = lcm(ab, c);

        long long low = 1;
        long long high = 2e9;

        while (low < high) {
            long long mid = low + (high - low) / 2;

            long long count =
                mid / a + mid / b + mid / c
                - mid / ab - mid / bc - mid / ac
                + mid / abc;

            if (count >= n) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
    }
};
