
class Solution {
public:
    char findKthBit(int n, int k) {

        /*
            BASE CASE:

            S1 = "0"

            If n == 1, the string contains only one character.
            Therefore, the only possible answer is '0'.
        */
        if (n == 1) {
            return '0';
        }

        /*
            STEP 1: Calculate the length of the current string.

            According to the problem:

            S1 = "0"
            S2 = S1 + "1" + reverse(invert(S1))
            S3 = S2 + "1" + reverse(invert(S2))

            The length of each new string is:

            length = 2 * previous_length + 1

            Therefore:

            Length of Sn = 2^n - 1
        */
        int length = (1 << n) - 1;

        /*
            STEP 2: Find the middle position.

            Since the string length is always odd:

            Middle position = (length / 2) + 1

            Here, k uses 1-based indexing.

            ceil(length / 2.0) gives the middle position.
        */

        // CASE 1: K lies in the first half.

        /*
            The first half of Sn is exactly S(n-1).

            Therefore, if k lies before the middle position,
            we can directly search for the same position
            in the previous string.
        */
        if (k < ceil(length / 2.0)) {

            return findKthBit(n - 1, k);
        }

        // CASE 2: K is the middle position.

        /*
            According to the construction:

            Sn = S(n-1) + "1" + reverse(invert(S(n-1)))

            The middle character is always '1'.

            Therefore, if k is the middle position,
            return '1' directly.
        */
        else if (k == ceil(length / 2.0)) {

            return '1';
        }

        // CASE 3: K lies in the second half.

        /*
            The second half is:

            reverse(invert(S(n-1)))

            This means two transformations are involved:

            1. Reverse:
               The position must be mapped to its
               corresponding position in S(n-1).

            2. Invert:
               The resulting bit must be flipped.

            Original position in the previous string:

            newK = length - (k - 1)

            This is equivalent to:

            newK = length - k + 1

            Recursively find the corresponding bit.
        */
        else {

            char ch = findKthBit(n - 1, length - (k - 1));

            /*
                STEP 3: Flip the resulting bit.

                If the recursive result is:
                    '0' -> '1'
                    '1' -> '0'

                This handles the inversion operation.
            */
            return (ch == '0') ? '1' : '0';
        }
    }
};
