
class Solution {
public:
    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {

        int n = gas.size();

        // Try every station as a possible starting point.
        for (int start = 0; start < n; start++) {

            // If we cannot even leave this station,
            // it cannot be a valid starting point.
            if (gas[start] < cost[start]) {
                continue;
            }

            int currGas = 0;
            int count = 0;
            int j = start;

            // Try to complete all n stations.
            while (count < n) {

                // Collect gas at the current station.
                currGas += gas[j];

                // Check whether we can travel to the next station.
                if (currGas < cost[j]) {
                    break;
                }

                // Spend gas to reach the next station.
                currGas -= cost[j];

                // Move to the next station circularly.
                j = (j + 1) % n;

                count++;
            }

            // If we visited all stations, this start is valid.
            if (count == n) {
                return start;
            }
        }

        // No valid starting station exists.
        return -1;
    }
};

class Solution {
public:
    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {

        int n = gas.size();

        // Calculate the total available gas.
        int sumGas = accumulate(gas.begin(), gas.end(), 0);

        // Calculate the total gas required to complete the circuit.
        int sumCost = accumulate(cost.begin(), cost.end(), 0);

        // If total gas is less than total cost,
        // completing the circuit is impossible.
        if (sumGas < sumCost) {
            return -1;
        }

        // Tracks the current gas balance from the chosen start.
        int total = 0;

        // Stores the potential starting station.
        int result = 0;

        for (int i = 0; i < n; i++) {

            // Net gas gained or lost at the current station.
            total += gas[i] - cost[i];

            // If the current journey fails here,
            // none of the stations from result to i
            // can be a valid starting point.
            if (total < 0) {

                // Reset the gas balance.
                total = 0;

                // Try the next station as the starting point.
                result = i + 1;
            }
        }

        // Total gas >= total cost guarantees that
        // the selected starting station can complete the circuit.
        return result;
    }
};
