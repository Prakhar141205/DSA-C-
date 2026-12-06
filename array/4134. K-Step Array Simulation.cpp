// Slight optimization to avoid unnecessary iterations when the array has stabilized
class Solution {
public:
    vector<int> simulateArray(vector<int>& nums, int k) {

        int n = nums.size();
        vector<int> updated(n);

        while(k--) {

            bool changed = false;

            for(int i = 0; i < n; i++) {

                int d = 0;

                if(i > 0 && nums[i] > nums[i-1]) {
                    d++;
                }

                if(i < n-1 && nums[i] <= nums[i+1]) {
                    d--;
                }

                updated[i] = nums[i] + d;

                if(updated[i] != nums[i]) {
                    changed = true;
                }
            }

            // No element changed: array has stabilized.
            if(!changed) {
                break;
            }

            nums = updated;
        }

        return nums;
    }
};


// Simulation as it is in the problem
class Solution {
public:
    vector<int> simulateArray(vector<int>& nums, int k) {
        vector<int> updated = nums;
        int n = nums.size();

        while(k--) {

        
        for(int i=0; i<n; i++) {
            int d = 0;

            if(i > 0 and nums[i] > nums[i-1]) {
                d++;
            }

            if(i < n-1 and nums[i] <= nums[i+1]) {
                d--;
            }

            updated[i] = nums[i] + d;

        }

        nums = updated;
        }
        return nums;
    }
};