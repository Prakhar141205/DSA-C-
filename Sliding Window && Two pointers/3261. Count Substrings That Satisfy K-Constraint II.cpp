
////////////////////////////////////////////// "Count Substrings That Satisfy K-Constraint I" //////////////////////////////////////////////
//Approach-1 (Using Brute Force)
//T.C : O(n^2)
//S.C : O(1)
class Solution {
public:
    int countKConstraintSubstrings(string s, int k) {
        int n = s.length();

        int result = 0;

        for(int i = 0; i < n; i++) {

            int count0 = 0;
            int count1 = 0;

            for(int j = i; j < n; j++) {
                if(s[j] == '0') {
                    count0++;
                } else {
                    count1++;
                }

                if(count0 <= k || count1 <= k) {
                    result += 1;
                } else {
                    break;
                }
            }
        }

        return result;
    }
};


////////////////////////////////////////////// "Count Substrings That Satisfy K-Constraint I" //////////////////////////////////////////////
//Approach-2 (Using Sliding Window)
//T.C : O(n)
//S.C : O(1)
class Solution {
public:
    int countKConstraintSubstrings(string s, int k) {
        int n = s.length();

        int result = 0;

        int count0 = 0;
        int count1 = 0;

        int i = 0;
        int j = 0;

        //T.C : O(n)
        while(j < n) {
            if(s[j] == '0') {
                count0++;
            } else {
                count1++;
            }

            while(count0 > k && count1 > k) { //unsatisfied window, keep shrinking
                if(s[i] == '0') {
                    count0--;
                } else {
                    count1--;
                }
                i++;
            }

            result += (j - i + 1);
            j++;
        }

        return result;
    }
};



////////////////////////////////////////////// "Count Substrings That Satisfy K-Constraint II" //////////////////////////////////////////////
//(Using Sliding Window and cumulative sum)
//T.C : O(n + Q), where n = s.length and Q = number of queries
//S.C : O(n)
class Solution {
public:
    vector<long long> countKConstraintSubstrings(string s, int k, vector<vector<int>>& queries) {
        int n = s.length();
        
        vector<int> leftMost(n, 0);
        vector<int> rightMost(n, 0);

        //leftMost[j] = i; //For index j, what is the left most valid index i until which we get valid substring
        int i = 0;
        int j = 0;
        unordered_map<char, int> mp;

        while(j < n) {
            mp[s[j]]++;
            while(mp['0'] > k && mp['1'] > k) {
                mp[s[i]]--;
                i++;
            }

            leftMost[j] = i;
            j++;
        }

        //rightMost[j] = i; //For index j, what is the right most valid index until which we get valid substring
        mp.clear();
        i = n-1;
        j = n-1;
        while( j >= 0) {
            mp[s[j]]++;
            while(mp['0'] > k && mp['1'] > k) {
                mp[s[i]]--;
                i--;
            }
            rightMost[j] = i;
            j--;
        }

        //tempValidSubstr[j] = number of valid substrings ending at index j
        vector<int> tempValidSubstr(n, 0);
        for(int j = 0; j < n; j++) {
            tempValidSubstr[j] = j - leftMost[j] + 1;
        }

        //cumSum
        vector<long long> cumSum(n, 0);
        cumSum[0] = tempValidSubstr[0];
        for(int i = 1; i < n; i++) {
            cumSum[i] = cumSum[i-1] + tempValidSubstr[i];
        }

        vector<long long> result;
        for(vector<int>& query : queries) {
            int low  = query[0];
            int high = query[1];

            int validRightIdx = min(high, rightMost[low]);

            long long length = validRightIdx - low + 1;

            long long tempResult = length * (length+1)/2;

            tempResult += cumSum[high] - cumSum[validRightIdx];

            result.push_back(tempResult);


        }

        return result;
      
    }
};


// properly commented code

class Solution {
public:
    vector<long long> countKConstraintSubstrings(
        string s, int k, vector<vector<int>>& queries) {

        int n = s.length();

        // STEP 1: Calculate leftMost array.
        //
        // leftMost[j] stores the minimum valid starting index
        // of a substring ending at index j.
        //
        // In other words, every substring [x, j] is valid
        // when x >= leftMost[j].

        vector<int> leftMost(n, 0);

        int i = 0;
        int j = 0;

        // Stores the frequency of 0s and 1s in the window.
        unordered_map<char, int> mp;

        // Expand the window from left to right.
        while (j < n) {

            // Include the current character in the window.
            mp[s[j]]++;

            // Shrink the window while it is invalid.
            // A window is invalid when both counts exceed k.
            while (mp['0'] > k && mp['1'] > k) {

                // Remove the leftmost character.
                mp[s[i]]--;

                // Move the left boundary forward.
                i++;
            }

            // Store the minimum valid starting index
            // for the substring ending at j.
            leftMost[j] = i;

            // Expand the window.
            j++;
        }


        // STEP 2: Calculate rightMost array.
        //
        // rightMost[j] stores the maximum valid ending index
        // of a substring starting at index j.
        //
        // Every substring [j, x] is valid when x <= rightMost[j].

        vector<int> rightMost(n, 0);

        // Reset the frequency map for the reverse traversal.
        mp.clear();

        // Start both pointers from the right side.
        i = n - 1;
        j = n - 1;

        // Traverse the string from right to left.
        while (j >= 0) {

            // Include the current character in the window.
            mp[s[j]]++;

            // Shrink the window from the right while invalid.
            while (mp['0'] > k && mp['1'] > k) {

                // Remove the rightmost character.
                mp[s[i]]--;

                // Move the right boundary backward.
                i--;
            }

            // Store the maximum valid ending index
            // for a substring starting at j.
            rightMost[j] = i;

            // Move the left boundary backward.
            j--;
        }


        // STEP 3: Calculate the number of valid substrings
        // ending at every index j.
        //
        // For an ending index j, valid starting positions are:
        // leftMost[j], leftMost[j] + 1, ..., j.
        //
        // Therefore, count = j - leftMost[j] + 1.

        vector<int> tempValidSubstr(n, 0);

        for (int j = 0; j < n; j++) {
            tempValidSubstr[j] = j - leftMost[j] + 1;
        }


        // STEP 4: Build the prefix sum array.
        //
        // cumSum[j] stores the total number of valid substrings
        // ending at all indices from 0 to j.

        vector<long long> cumSum(n, 0);

        cumSum[0] = tempValidSubstr[0];

        for (int j = 1; j < n; j++) {

            cumSum[j] = cumSum[j - 1] + tempValidSubstr[j];
        }


        // STEP 5: Process all range queries [L, R].
        vector<long long> result;

        for (vector<int>& query : queries) {

            int low = query[0];
            int high = query[1];

            // Find the last ending index within [L, R]
            // for which every substring starting at L
            // and ending up to this index is valid.
            //
            // rightMost[L] gives the maximum valid ending
            // position for a substring starting at L.
            //
            // We cannot go beyond the query's right boundary.
            int validRightIdx = min(high, rightMost[low]);


            // STEP 6: Count valid substrings in the first part.
            //
            // For ending positions:
            // L, L+1, ..., validRightIdx
            //
            // All substrings starting within [L, ending position]
            // are valid.
            //
            // Their total count is:
            // 1 + 2 + 3 + ... + length
            //
            // Using the arithmetic progression formula:
            // length * (length + 1) / 2.

            long long length = validRightIdx - low + 1;

            long long tempResult = length * (length + 1) / 2;


            // STEP 7: Count valid substrings in the remaining part.
            //
            // For ending positions after validRightIdx,
            // use the precomputed prefix sum.
            //
            // cumSum[high] gives the total count up to high.
            // cumSum[validRightIdx] removes the first part.

            tempResult += cumSum[high] - cumSum[validRightIdx];


            // Store the answer for the current query.
            result.push_back(tempResult);
        }

        return result;
    }
};


// Using segment Tree

class SegmentTree {
public:
    vector<int> segmentTree;

    SegmentTree(vector<int>& nums) {
        int n = nums.size();
        segmentTree.resize(4 * n);

        buildSegmentTree(0, 0, n - 1, nums);
    }

    // Build a segment tree storing minimum values.
    void buildSegmentTree(int i, int l, int r, vector<int>& nums) {

        if (l == r) {
            segmentTree[i] = nums[l];
            return;
        }

        int mid = l + (r - l) / 2;

        buildSegmentTree(2 * i + 1, l, mid, nums);
        buildSegmentTree(2 * i + 2, mid + 1, r, nums);

        segmentTree[i] = min(
            segmentTree[2 * i + 1],
            segmentTree[2 * i + 2]
        );
    }

    // Range minimum query.
    int querySegmentTree(int start, int end,
                         int i, int l, int r) {

        // No overlap.
        if (l > end || r < start) {
            return INT_MAX;
        }

        // Complete overlap.
        if (l >= start && r <= end) {
            return segmentTree[i];
        }

        int mid = l + (r - l) / 2;

        int left = querySegmentTree(
            start, end, 2 * i + 1, l, mid
        );

        int right = querySegmentTree(
            start, end, 2 * i + 2, mid + 1, r
        );

        return min(left, right);
    }

    int query(int l, int r, int n) {
        return querySegmentTree(l, r, 0, 0, n - 1);
    }
};

class Solution {
public:
    vector<long long> countKConstraintSubstrings(
        string s, int k, vector<vector<int>>& queries) {

        int n = s.length();

        // STEP 1: Calculate leftMost using sliding window.
        // leftMost[j] stores the minimum valid starting index
        // for a substring ending at index j.
        vector<int> leftMost(n, 0);

        int i = 0;
        unordered_map<char, int> mp;

        for (int j = 0; j < n; j++) {

            mp[s[j]]++;

            // A substring is invalid only when
            // both zero count and one count exceed k.
            while (mp['0'] > k && mp['1'] > k) {
                mp[s[i]]--;
                i++;
            }

            leftMost[j] = i;
        }

        // STEP 2: Build a segment tree over leftMost.
        SegmentTree segTree(leftMost);

        // STEP 3: Calculate the number of valid substrings
        // ending at every index.
        vector<long long> tempValidSubstr(n, 0);

        for (int j = 0; j < n; j++) {
            tempValidSubstr[j] = j - leftMost[j] + 1;
        }

        // STEP 4: Build prefix sum over valid substring counts.
        vector<long long> cumSum(n, 0);

        cumSum[0] = tempValidSubstr[0];

        for (int j = 1; j < n; j++) {
            cumSum[j] = cumSum[j - 1] + tempValidSubstr[j];
        }

        // STEP 5: Process queries.
        vector<long long> result;

        for (vector<int>& query : queries) {

            int L = query[0];
            int R = query[1];

            // Find the first index j in [L, R] where
            // leftMost[j] >= L.
            //
            // Before this index, leftMost[j] < L.
            // Those substrings would start before the query range.
            int low = L;
            int high = R;
            int boundary = R + 1;

            while (low <= high) {

                int mid = low + (high - low) / 2;

                // Segment tree gives minimum leftMost
                // in the range [L, mid].
                int minLeft = segTree.query(L, mid, n);

                if (minLeft >= L) {
                    boundary = mid;
                    high = mid - 1;
                } else {
                    low = mid + 1;
                }
            }

            // If boundary is R + 1, all ending positions
            // in [L, R] have leftMost < L.
            if (boundary == R + 1) {
                long long len = R - L + 1;
                result.push_back(len * (len + 1) / 2);
                continue;
            }

            // For ending positions [L, boundary - 1],
            // all substrings starting within [L, j] are valid.
            long long len = boundary - L;

            long long tempResult = len * (len + 1) / 2;

            // For ending positions [boundary, R],
            // use the precomputed valid substring counts.
            tempResult += cumSum[R] - cumSum[boundary - 1];

            result.push_back(tempResult);
        }

        return result;
    }
};
