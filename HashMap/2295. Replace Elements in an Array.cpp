
class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {

        int n = nums.size();

        // Stores the index of every element.
        // eleToIdx[value] = index
        unordered_map<int, int> eleToIdx;

        // Initially, map every array element to its index.
        for (int i = 0; i < n; i++) {
            eleToIdx[nums[i]] = i;
        }

        // Process all replacement operations in order.
        for (int i = 0; i < operations.size(); i++) {

            int oldValue = operations[i][0];
            int newValue = operations[i][1];

            // Find the index where oldValue currently exists.
            int idx = eleToIdx[oldValue];

            // Replace the old value with the new value.
            nums[idx] = newValue;

            // Update the index mapping for the new value.
            eleToIdx[newValue] = idx;

            // Remove the old value's mapping because
            // it no longer exists in the array.
            eleToIdx.erase(oldValue);
        }

        return nums;
    }
};



class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {

        // Maps each index to its current value.
        unordered_map<int, int> idxToValue;

        // Initialize index-to-value mapping.
        for (int i = 0; i < nums.size(); i++) {
            idxToValue[i] = nums[i];
        }

        // Maps each value to its current index.
        unordered_map<int, int> valueToIdx;

        for (int i = 0; i < nums.size(); i++) {
            valueToIdx[nums[i]] = i;
        }

        // Process all replacement operations.
        for (auto &op : operations) {

            int oldValue = op[0];
            int newValue = op[1];

            // Find the index of the old value.
            int idx = valueToIdx[oldValue];

            // Update the value at that index.
            idxToValue[idx] = newValue;

            // Remove the old value mapping.
            valueToIdx.erase(oldValue);

            // Store the new value's index.
            valueToIdx[newValue] = idx;
        }

        // Construct the final array.
        vector<int> result(nums.size());

        for (int i = 0; i < nums.size(); i++) {
            result[i] = idxToValue[i];
        }

        return result;
    }
};
