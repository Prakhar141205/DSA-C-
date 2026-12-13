
class Solution {
public:
    string replaceDigits(string s) {

        // Traverse the string from left to right.
        for(int i = 1; i < s.length(); i += 2) {

            // Convert the digit character into an integer.
            int shift = s[i] - '0';

            // Shift the previous character by the given amount.
            // For example: 'a' + 1 = 'b'.
            s[i] = s[i-1] + shift;
        }

        // Return the modified string.
        return s;
    }
};

/*
    TIME COMPLEXITY: O(n)

    1. We traverse the string once.
    2. We visit only odd indices, approximately n/2 positions.
    3. Each operation takes O(1).

    Therefore, O(n/2) = O(n).

    SPACE COMPLEXITY: O(1)

    We modify the original string directly.
    No additional data structure is used.
*/
