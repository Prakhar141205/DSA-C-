class Solution {
public:
    string makeLargestSpecial(string s) {

        // Stores the recursively optimized primitive
        // special substrings
        vector<string> specials;

        int start = 0;  // Starting index of the current primitive
        int sum = 0;    // Balance: '1' contributes +1, '0' contributes -1

        // Traverse the string to identify primitive special substrings
        for (int i = 0; i < s.length(); i++) {

            // Update balance based on the current character
            sum += (s[i] == '1') ? 1 : -1;

            // When balance becomes 0, a primitive special
            // substring has been identified from start to i
            if (sum == 0) {

                // Remove the outermost '1' and '0'
                // to extract the inner special string
                string inner = s.substr(start + 1, i - start - 1);

                // Recursively optimize the inner string,
                // then wrap it with the outermost '1' and '0'
                specials.push_back("1" + makeLargestSpecial(inner) + "0");

                // Move start to the beginning of the next primitive
                start = i + 1;
            }
        }

        // Sort the optimized primitive substrings in
        // descending lexicographical order
        sort(begin(specials), end(specials), greater<string>());

        // Concatenate the sorted primitive substrings
        string result;

        for (string &str : specials) {
            result += str;
        }

        // Return the lexicographically largest special string
        return result;
    }
};


//Approach : (Recursion)
//T.C : ~O(n^2)
//S.C : O(n) stack space and to store special substrings
class Solution {
public:
    string makeLargestSpecial(string s) {
        vector<string> specials;

        int start = 0;
        int sum = 0;

        for(int i = 0; i < s.length(); i++) {
            sum += s[i] == '1' ? 1 : -1;

            if(sum == 0) {
                string inner = s.substr(start+1, i-start-1);
                specials.push_back("1" + makeLargestSpecial(inner) + "0");
                start = i+1;
            }
        }


        sort(begin(specials), end(specials), greater<string>());

        string result;
        for(string &str : specials) {
            result += str;
        }

        return result;    
    }
};
