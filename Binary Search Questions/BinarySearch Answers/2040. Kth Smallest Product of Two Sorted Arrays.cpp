
class Solution {
public:

    // ---------------------------------------------------------
    // FUNCTION: findCountSmallest()
    //
    // PURPOSE:
    // Count the number of pairs (i, j) for which:
    //
    // nums1[i] * nums2[j] <= midProduct
    //
    // We fix one element from nums1 and binary search
    // in nums2 to count valid products.
    // ---------------------------------------------------------

    long long findCountSmallest(
        vector<int>& nums1,
        vector<int>& nums2,
        long long midProduct
    ) {

        long long productsCount = 0;

        int n = nums2.size();

        // Fix one element from nums1 at a time.
        for (int i = 0; i < nums1.size(); i++) {

            // -------------------------------------------------
            // CASE 1: nums1[i] is POSITIVE or ZERO.
            //
            // Since nums2 is sorted in ascending order,
            // products will also be sorted in ascending order.
            //
            // We need to find the LAST index where:
            // nums1[i] * nums2[index] <= midProduct
            //
            // All elements before or at that index are valid.
            // -------------------------------------------------

            if (nums1[i] >= 0) {

                int l = 0;
                int r = n - 1;

                // -1 means no valid index has been found yet.
                int m = -1;

                while (l <= r) {

                    int mid = l + (r - l) / 2;

                    // Use 1LL to prevent integer overflow.
                    long long product =
                        1LL * nums1[i] * nums2[mid];

                    if (product <= midProduct) {

                        // Current index is valid.
                        m = mid;

                        // Search for a larger valid index.
                        l = mid + 1;

                    } else {

                        // Product is too large.
                        r = mid - 1;
                    }
                }

                // Valid indices: 0 to m.
                // Number of valid products = m + 1.
                productsCount += (m + 1);
            }

            // -------------------------------------------------
            // CASE 2: nums1[i] is NEGATIVE.
            //
            // Multiplying a sorted array by a negative number
            // reverses the product order.
            //
            // Products will now be sorted in DESCENDING order.
            //
            // We need to find the FIRST index where:
            // nums1[i] * nums2[index] <= midProduct
            //
            // All elements from that index to n-1 are valid.
            // -------------------------------------------------

            else {

                int l = 0;
                int r = n - 1;

                // n means no valid index has been found.
                int m = n;

                while (l <= r) {

                    int mid = l + (r - l) / 2;

                    long long product =
                        1LL * nums1[i] * nums2[mid];

                    if (product <= midProduct) {

                        // Current index is valid.
                        m = mid;

                        // Search for an earlier valid index.
                        r = mid - 1;

                    } else {

                        // Product is too large.
                        l = mid + 1;
                    }
                }

                // Valid indices: m to n-1.
                // Number of valid products = n - m.
                productsCount += (n - m);
            }
        }

        return productsCount;
    }


    // ---------------------------------------------------------
    // FUNCTION: kthSmallestProduct()
    //
    // PURPOSE:
    // Binary search on the answer.
    //
    // Find the smallest product value for which at least
    // k pairs have a product <= that value.
    // ---------------------------------------------------------

    long long kthSmallestProduct(
        vector<int>& nums1,
        vector<int>& nums2,
        long long k
    ) {

        long long result = 0;

        // Minimum and maximum possible product values.
        long long l = -1e10;
        long long r = 1e10;

        while (l <= r) {

            // Calculate middle product value.
            long long midProduct = l + (r - l) / 2;

            // Count how many pairs have product <= midProduct.
            long long countSmallest =
                findCountSmallest(nums1, nums2, midProduct);

            // -------------------------------------------------
            // If at least k products are <= midProduct:
            //
            // The kth smallest product is midProduct
            // or something smaller.
            //
            // Store the possible answer and search left.
            // -------------------------------------------------

            if (countSmallest >= k) {

                result = midProduct;

                r = midProduct - 1;
            }

            // -------------------------------------------------
            // If fewer than k products are <= midProduct:
            //
            // We need a larger product value.
            // Search right.
            // -------------------------------------------------

            else {

                l = midProduct + 1;
            }
        }

        return result;
    }
};


class Solution {
public:
    // Counts the number of pairs (a, b) such that:
    // a * b <= x
    long long countLE(long long x,
                      const vector<int>& A,
                      const vector<int>& B) {

        long long count = 0;
        int n = B.size();

        // Case 1: x is non-negative
        if (x >= 0) {

            int jPos = n - 1;
            int jNeg = n - 1;

            for (int a : A) {

                // Case 1.1: a is positive
                if (a > 0) {

                    // Move left while product is greater than x
                    while (jPos >= 0 &&
                           1LL * a * B[jPos] > x) {
                        jPos--;
                    }

                    // All elements from 0 to jPos are valid
                    count += jPos + 1;
                }

                // Case 1.2: a is zero
                else if (a == 0) {

                    // 0 <= x, so all n pairs are valid
                    count += n;
                }

                // Case 1.3: a is negative
                else {

                    // Move left while product is <= x
                    while (jNeg >= 0 &&
                           1LL * a * B[jNeg] <= x) {
                        jNeg--;
                    }

                    // All elements after jNeg are valid
                    count += n - 1 - jNeg;
                }
            }
        }

        // Case 2: x is negative
        else {

            int jPos = 0;
            int jNeg = 0;

            for (int a : A) {

                // Case 2.1: a is positive
                if (a > 0) {

                    // Move right while product is <= x
                    while (jPos < n &&
                           1LL * a * B[jPos] <= x) {
                        jPos++;
                    }

                    // Valid elements are from 0 to jPos - 1
                    count += jPos;
                }

                // Case 2.2: a is zero
                else if (a == 0) {

                    // 0 > x, so no valid pairs
                    continue;
                }

                // Case 2.3: a is negative
                else {

                    // Move right while product is greater than x
                    while (jNeg < n &&
                           1LL * a * B[jNeg] > x) {
                        jNeg++;
                    }

                    // All elements from jNeg to n - 1 are valid
                    count += n - jNeg;
                }
            }
        }

        return count;
    }

    long long kthSmallestProduct(vector<int>& nums1,
                                 vector<int>& nums2,
                                 long long k) {

        // Always use the smaller array as the outer loop
        if (nums1.size() > nums2.size()) {
            return kthSmallestProduct(nums2, nums1, k);
        }

        // Minimum and maximum possible product boundaries
        long long lo = -1e10;
        long long hi = 1e10;

        // Binary search on the answer
        while (lo < hi) {

            long long mid = lo + (hi - lo) / 2;

            // Count products <= mid
            long long cnt = countLE(mid, nums1, nums2);

            if (cnt < k) {

                // Fewer than k products: answer is greater
                lo = mid + 1;
            }
            else {

                // At least k products: answer may be mid or smaller
                hi = mid;
            }
        }

        return lo;
    }
};

/*
Time Complexity:

Let:
n = size of the smaller array
m = size of the larger array
R = range of possible product values

1. countLE():
   - Both pointers move in only one direction.
   - Each pointer moves at most m positions.
   - Outer loop processes n elements.
   - Total: O(n + m).

2. Binary Search:
   - Searches over the product range.
   - Number of iterations: O(log R).
   - Each iteration calls countLE().

Total Time Complexity:
O((n + m) * log R)

Auxiliary Space Complexity:
O(1)

Note:
1LL is used to convert multiplication to long long
and prevent integer overflow.
*/
