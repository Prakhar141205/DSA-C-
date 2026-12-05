
class Solution {
public:
    string resultingString(string s) {

        // Using a string as a stack.
        // back()   -> accesses the top element.
        // pop_back() -> removes the top element.
        // push_back() -> inserts a new element.
        string st = "";

        // STEP 1: Traverse every character in the input.
        for (auto c : s) {

            // STEP 2: Check whether the current character
            // and the last character in our result are adjacent
            // in the circular alphabet.
            if (!st.empty() &&
                (
                    abs(st.back() - c) == 1 ||
                    (c == 'z' && st.back() == 'a') ||
                    (c == 'a' && st.back() == 'z')
                )) {

                // Adjacent characters cancel each other.
                // Remove the last character.
                st.pop_back();

            } else {

                // No valid adjacent pair.
                // Keep the current character.
                st.push_back(c);
            }
        }

        // The string already maintains the correct order.
        return st;
    }
};


class Solution {
public:
    string resultingString(string s) {

        // Stack stores characters that have not been removed.
        stack<char> st;

        // STEP 1: Traverse the input string.
        // Time: O(n) - Each character is processed exactly once.
        for (auto c : s) {

            // STEP 2: Check whether the current character
            // and the stack's top character are adjacent
            // in the circular alphabet.
            if (!st.empty() &&
                (
                    abs(st.top() - c) == 1 ||
                    (c == 'z' && st.top() == 'a') ||
                    (c == 'a' && st.top() == 'z')
                )) {

                // Adjacent characters cancel each other.
                // Remove the previous character.
                st.pop();

            } else {

                // No adjacent pair found.
                // Keep the current character for future comparisons.
                st.push(c);
            }
        }

        // STEP 3: Construct the answer from the stack.
        // Stack gives characters in reverse order (LIFO).
        string ans = "";

        // Time: O(n) - Each remaining character is extracted once.
        while (!st.empty()) {
            ans += st.top();
            st.pop();
        }

        // STEP 4: Reverse to restore the original relative order.
        // Time: O(n).
        reverse(ans.begin(), ans.end());

        return ans;
    }
};
