// Single pass soluton without storing the individual tokens 
class Solution {
public:
    string decryptMessage(string s) {

        string ans;
        int n = s.size();
        int i = 0;

        while(i < n) {

            // Find the position of '#'
            int hash = i;

            while(hash < n && s[hash] != '#') {
                hash++;
            }

            // Extract the encryption key after '#'
            int key = 0;
            int j = hash + 1;

            while(j < n && isdigit(s[j])) {
                key = (key * 10 + (s[j] - '0')) % 26;
                j++;
            }

            // Decrypt all characters before '#'
            for(int k = i; k < hash; k++) {

                int shifted = (s[k] - 'a' - key + 26) % 26;

                ans += char('a' + shifted);
            }

            // Add space between decrypted words
            if(j < n) {
                ans += ' ';
            }

            // Move to the beginning of the next token
            i = j + 1;
        }

        return ans;
    }
};
