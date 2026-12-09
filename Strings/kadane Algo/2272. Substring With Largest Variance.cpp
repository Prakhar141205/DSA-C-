// Approach-2 (26 * 26 * n)
class Solution {
public:
    int largestVariance(string s) {

        // count[i] stores the total frequency of character ('a' + i) in the string.
        vector<int> count(26, 0);

        // Calculate the frequency of each character in the string.
        for(char &ch : s) {
            count[ch-'a']++;
        }

        int result = 0;

        // Try every character as the high-frequency character (first).
        for (char first = 'a'; first <= 'z'; ++first) {

            // Try every character as the low-frequency character (second).
            for (char second = 'a'; second <= 'z'; ++second) {

                // Skip the pair if either character is absent from the string.
                if (count[first-'a'] == 0 || count[second-'a'] == 0) 
                    continue;

                // Tracks the frequency of 'first' in the current substring.
                int firstCount = 0;

                // Tracks the frequency of 'second' in the current substring.
                int secondCount = 0;

                // True if we have discarded a previous substring containing
                // the low-frequency character ('second').
                bool pastLowFreq = false;

                // Traverse the string to find the maximum variance
                // for the current pair of characters.
                for (const char& ch : s) {

                    // Increase firstCount whenever we encounter 'first'.
                    if (ch == first) ++firstCount;

                    // Increase secondCount whenever we encounter 'second'.
                    if (ch == second) ++secondCount;

                    // A valid substring must contain at least one 'second'.
                    if (secondCount > 0) {

                        // Variance = frequency of first - frequency of second.
                        result = max(result, firstCount - secondCount);

                    } else {

                        // If we previously discarded a substring containing
                        // 'second', we can consider keeping one such character.
                        if (pastLowFreq) {
                            result = max(result, firstCount - 1);
                        }
                    } 

                    // If the low-frequency character appears more times
                    // than the high-frequency character, the current segment
                    // cannot produce a positive maximum variance.
                    if (secondCount > firstCount) {

                        // Reset both frequencies and start a new segment.
                        secondCount = 0;
                        firstCount = 0;

                        // Remember that the discarded segment contained
                        // at least one occurrence of 'second'.
                        pastLowFreq = true;
                    }
                }
            }
        }

        // Return the maximum variance found among all character pairs.
        return result;
    }
};

/*
    TIME COMPLEXITY: O(26 * 26 * n)

    1. Building the frequency array takes O(n).
    2. The outer loop runs for 26 characters.
    3. The inner loop runs for 26 characters.
    4. For every pair, we traverse the string once, taking O(n).

    Total = O(n + 26 * 26 * n)
          = O(26 * 26 * n)
          = O(n), since 26 is constant.

    SPACE COMPLEXITY: O(26) = O(1)

    The count vector stores frequencies of only 26 lowercase English
    characters. All other variables use constant space.
*/