
class Solution {
public:
    char kthCharacter(long long k, vector<int>& operations) {

        // BASE CASE:
        // Initially, the string contains only one character: "a".
        // Therefore, the 1st character will always be 'a'.
        if (k == 1) {
            return 'a';
        }

        int n = operations.size();

        int opType;          // Stores the operation type (0 or 1).
        long long len = 1;   // Initially, the string length is 1.
        long long newK;      // Position of the required character
                             // in the previous version of the string.

        /*
            STEP 1: Find the operation that first creates
                    a string of length >= k.

            Every operation doubles the string length.

            Example:
            Initial string: a       -> length 1
            Operation 0:    aa      -> length 2
            Operation 1:    aabb    -> length 4
            Operation 2:    aabbccdd -> length 8 (illustrative)

            We stop at the first operation where len >= k.
        */
        for (int i = 0; i < n; i++) {

            // Each operation doubles the current string length.
            len *= 2;

            // The required character must have been created
            // during this operation.
            if (len >= k) {

                // Store the operation responsible for creating
                // the required position.
                opType = operations[i];

                /*
                    The previous string had length len / 2.

                    If k lies in the first half:
                        Its position remains k.

                    If k lies in the second half:
                        Its corresponding position in the
                        previous string is k - len / 2.

                    Since we are searching for the first operation
                    where len >= k, k lies in the second half
                    (except when k is exactly at the boundary,
                    where it maps to the last position of the first half).
                */
                newK = k - len / 2;

                // We have identified the responsible operation.
                break;
            }
        }

        /*
            STEP 2: REVERSE THE OPERATION.

            Instead of constructing the entire string, recursively
            find the character at newK in the previous string.

            This reduces the problem to a smaller value of k.
        */
        char res = kthCharacter(newK, operations);

        /*
            STEP 3: APPLY THE EFFECT OF THE OPERATION.

            Operation 0:
                The second half is an unchanged copy.
                Therefore, return the previous character.

            Operation 1:
                Every character in the second half is shifted
                forward by one position in the alphabet.

                Example:
                a -> b
                b -> c
                ...
                y -> z
                z -> a
        */
        if (opType == 0) {
            return res;
        }

        // Handle alphabet wrap-around.
        if (res == 'z') {
            return 'a';
        }

        // Shift the character by one position.
        return res + 1;
    }
};
