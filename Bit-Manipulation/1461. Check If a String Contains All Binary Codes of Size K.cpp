
class Solution {
public:
    bool hasAllCodes(string s, int k) {

        // STEP 1: Create an unordered_set to store
        // all unique binary substrings of length k.
        unordered_set<string> st;

        int n = s.length();

        // STEP 2: Calculate the total number of possible
        // binary codes of length k.
        // Each position can contain either 0 or 1.
        // Therefore, total combinations = 2^k.
        int codes = (1 << k);

        // STEP 3: Generate every possible substring
        // of length k using a sliding window.
        for (int i = 0; i <= n - k; i++) {

            // Extract a substring of length k
            // starting from index i.
            string temp = s.substr(i, k);

            // STEP 4: Check whether this binary code
            // has already been encountered.
            if (st.find(temp) == st.end()) {

                // If it is new, insert it into the set.
                st.insert(temp);

                // Decrease the number of codes still missing.
                codes--;
            }

            // STEP 5: If all possible binary codes
            // have been encountered, return true.
            if (codes == 0) {
                return true;
            }
        }

        // If some binary codes are still missing,
        // return false.
        return false;
    }
};

// store all the substrings of length k in a set and check the size 

class Solution {
public:
    bool hasAllCodes(string s, int k) {
        set<string> st;
        int n = s.length();

        for(int i=0; i<n-k; i++) {

            string t = s.substr(i, k);
            if(st.find(t) == st.end()){
                st.insert(t);
            }    
        }

        return st.size() == (1 << k) ;
    } 
};