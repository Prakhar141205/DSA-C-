
class Solution {
public:
    int minimumBuckets(string hamsters) {

        int n = hamsters.size();
        int buckets = 0;

        for (int i = 0; i < n; i++) {

            // We only need to handle hamster positions.
            if (hamsters[i] == 'H') {

                // Case 1: Already fed by a bucket on the left.
                if (i > 0 && hamsters[i - 1] == 'B') {
                    continue;
                }

                // Case 2: Place a bucket on the right.
                // This may also feed the next hamster.
                if (i + 1 < n && hamsters[i + 1] == '.') {
                    hamsters[i + 1] = 'B';
                    buckets++;
                }

                // Case 3: Right is unavailable, but left is empty.
                else if (i > 0 && hamsters[i - 1] == '.') {
                    hamsters[i - 1] = 'B';
                    buckets++;
                }

                // Case 4: No available position for a bucket.
                else {
                    return -1;
                }
            }
        }

        return buckets;
    }
};

// without manipulating the string
//T.C : O(n)
//S.C : O(1)
class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();

        int count = 0;
        int i = 0;

        while(i < n) {
            if(hamsters[i] == 'H') {
                if(i+1 < n && hamsters[i+1] == '.') {
                    count++;
                    i += 3;
                } else if(i-1 >= 0 && hamsters[i-1] == '.') {
                    count++;
                    i += 1;
                } else {
                    return -1;
                }
            } else {
                i++;
            }
        }

        return count;
    }
};

