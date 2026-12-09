
/***************************************************************************
    LeetCode 2272: Substring With Largest Variance

    Approach: Modified Kadane's Algorithm

    T.C: O(26 * 26 * n) = O(n)
    S.C: O(26) = O(1)

    Idea:
    1. Select every ordered pair of distinct characters.
    2. Treat first character as +1.
    3. Treat second character as -1.
    4. Find the maximum subarray sum containing
       at least one occurrence of the second character.

    The second character must be present in the substring.
***************************************************************************/

class Solution {
public:
    int largestVariance(string s) {

        int n = s.length();

        // STEP 1: Count frequency of each character.
        // T.C: O(n)
        // S.C: O(26) = O(1)

        vector<int> count(26, 0);

        for(char ch : s) {
            count[ch - 'a']++;
        }

        int result = 0;

        // STEP 2: Try every ordered pair of distinct characters.
        // T.C: O(26 * 26)

        for(char first = 'a'; first <= 'z'; first++) {

            for(char second = 'a'; second <= 'z'; second++) {

                // Both characters must exist in the string.
                // They must also be different.

                if(first == second ||
                   count[first - 'a'] == 0 ||
                   count[second - 'a'] == 0) {
                    continue;
                }

                int firstCount = 0;
                int secondCount = 0;

                // Indicates whether we have discarded a
                // previous segment containing the second character.
                bool pastLowFreq = false;

                // STEP 3: Modified Kadane's traversal.
                // T.C: O(n) for each character pair.

                for(char ch : s) {

                    if(ch == first) {
                        firstCount++;
                    }

                    if(ch == second) {
                        secondCount++;
                    }

                    // A valid substring must contain at least
                    // one occurrence of the second character.
                    if(secondCount > 0) {

                        result = max(
                            result,
                            firstCount - secondCount
                        );
                    }

                    // If secondCount > firstCount, the current
                    // segment has a negative difference.
                    // Reset it to start a potentially better segment.
                    if(secondCount > firstCount) {

                        firstCount = 0;
                        secondCount = 0;

                        // Remember that we have discarded a segment
                        // containing at least one second character.
                        pastLowFreq = true;
                    }

                    // If we have previously discarded a segment
                    // containing second, we can consider a new
                    // segment with one second character included.
                    else if(pastLowFreq) {

                        result = max(
                            result,
                            firstCount - 1
                        );
                    }
                }
            }
        }

        return result;
    }
};


/***************************************************************************
    Approach: Brute Force using Set + Frequency Array

    T.C: O(n^2)
    S.C: O(1) auxiliary space

    Explanation:
    - Generate all possible substrings: O(n^2)
    - For every substring, scan 26 characters: O(26)
    - Insert at most 26 elements into set: O(26 * log 26)

    Total:
    O(n^2 * (26 + 26*log26)) = O(n^2)
    Since 26 is constant.

    Space:
    - Frequency array: O(26)
    - Set: O(26)
    Overall: O(1)
***************************************************************************/

class Solution {
public:
    int largestVariance(string s) {

        int n = s.length();
        int ans = 0;

        // Generate all substrings starting from index i
        for(int i = 0; i < n; i++) {

            // Frequency array for current substring
            vector<int> freq(26, 0);

            for(int j = i; j < n; j++) {

                // Include s[j] in the current substring
                // T.C: O(1)
                freq[s[j] - 'a']++;

                // Stores {frequency, character}
                // Automatically sorted in ascending order
                // T.C: O(1) to create an empty set
                set<pair<int, char>> st;

                // Insert all characters present in substring
                // T.C: O(26 * log 26) = O(1)
                for(int k = 0; k < 26; k++) {

                    if(freq[k] > 0) {
                        st.insert({freq[k], char('a' + k)});
                    }
                }

                // At least two distinct characters must exist
                // T.C: O(1)
                if(st.size() >= 2) {

                    // Smallest and largest frequencies
                    // T.C: O(1) each
                    int minimum = st.begin()->first;
                    int maximum = st.rbegin()->first;

                    // Update maximum variance
                    // T.C: O(1)
                    ans = max(ans, maximum - minimum);
                }
            }
        }

        return ans;
    }
};


/***************************************************************************
    Approach: Brute Force using Two Priority Queues + Frequency Array

    T.C: O(n^2)
    S.C: O(1) auxiliary space

    Explanation:
    - Generate all possible substrings: O(n^2)
    - For every substring:
        - Scan 26 characters: O(26)
        - Insert at most 26 elements into max heap: O(26 log 26)
        - Insert at most 26 elements into min heap: O(26 log 26)

    Total:
    O(n^2 * (26 + 52*log26)) = O(n^2)
    Since 26 is constant.

    Space:
    - Frequency array: O(26)
    - Two priority queues: O(26)
    Overall: O(1)
***************************************************************************/

class Solution {
public:
    int largestVariance(string s) {

        int n = s.length();
        int ans = 0;

        // Generate all substrings starting from index i
        for(int i = 0; i < n; i++) {

            // Frequency array for current substring
            vector<int> freq(26, 0);

            for(int j = i; j < n; j++) {

                // Include s[j] in the current substring
                // T.C: O(1)
                freq[s[j] - 'a']++;

                // Max heap: largest frequency at the top
                priority_queue<pair<int, char>> maxPQ;

                // Min heap: smallest frequency at the top
                priority_queue<
                    pair<int, char>,
                    vector<pair<int, char>>,
                    greater<pair<int, char>>
                > minPQ;

                // Insert characters present in substring
                // T.C: O(26 log 26) for each heap
                for(int k = 0; k < 26; k++) {

                    if(freq[k] > 0) {

                        maxPQ.push({freq[k], char('a' + k)});
                        minPQ.push({freq[k], char('a' + k)});
                    }
                }

                // Need at least two distinct characters
                // T.C: O(1)
                if(maxPQ.size() >= 2) {

                    // Get maximum and minimum frequencies
                    // T.C: O(1) each
                    int maximum = maxPQ.top().first;
                    int minimum = minPQ.top().first;

                    // Update maximum variance
                    // T.C: O(1)
                    ans = max(ans, maximum - minimum);
                }
            }
        }

        return ans;
    }
};



/***************************************************************************
    Approach: Brute Force using Sorted Map + Frequency Array

    T.C: O(n^2)
    S.C: O(1) auxiliary space

    For every substring:
    - Update frequency: O(log 26) for map update
    - Build frequency map: O(26 log 26)
    - Get minimum and maximum frequency: O(1)

    Total:
    O(n^2 * 26 log 26) = O(n^2)
    Since 26 is constant.

    Space:
    - Frequency array: O(26)
    - Map: O(26)
    Overall: O(1)
***************************************************************************/

class Solution {
public:
    int largestVariance(string s) {

        int n = s.length();
        int ans = 0;

        for(int i = 0; i < n; i++) {

            vector<int> freq(26, 0);

            for(int j = i; j < n; j++) {

                // Update frequency of current character
                freq[s[j] - 'a']++;

                // Map: {frequency, number of characters}
                map<int, int> mp;

                // Build frequency map
                for(int k = 0; k < 26; k++) {

                    if(freq[k] > 0) {
                        mp[freq[k]]++;
                    }
                }

                // At least two distinct characters must exist
                if(mp.size() >= 2) {

                    int minimum = mp.begin()->first;
                    int maximum = mp.rbegin()->first;

                    ans = max(ans, maximum - minimum);
                }
            }
        }

        return ans;
    }
};
