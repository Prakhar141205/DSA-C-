
class Solution {
public:
    int maxIceCream(vector<int>& costs, int coins) {

        int n = costs.size();

        // Find the maximum ice cream cost.
        int maxCost = *max_element(costs.begin(), costs.end());

        // cnt[i] stores the number of ice creams costing i.
        vector<int> cnt(maxCost + 1, 0);

        // Build the frequency array.
        for (int cost : costs) {
            cnt[cost]++;
        }

        int ans = 0;

        // Traverse costs in increasing order.
        for (int cost = 0; cost <= maxCost; cost++) {

            // No money left to purchase ice creams.
            if (coins <= 0) break;

            // Skip costs that have no ice creams.
            if (cnt[cost] == 0) continue;

            // Handle zero-cost ice creams separately
            // to avoid division by zero.
            if (cost == 0) {
                ans += cnt[cost];
                continue;
            }

            // Calculate how many ice creams of this cost
            // we can afford with the remaining coins.
            int canBuy = coins / cost;

            // Buy as many as possible, but not more than available.
            int buy = min(cnt[cost], canBuy);

            // Update the answer.
            ans += buy;

            // Deduct the total amount spent.
            coins -= buy * cost;

            // If we couldn't buy all ice creams at this cost,
            // we cannot afford any more expensive ice creams.
            if (buy < cnt[cost]) {
                break;
            }
        }

        return ans;
    }
};

class Solution {
public:
    int maxIceCream(vector<int>& costs, int coins) {

        // Sort costs in ascending order.
        sort(costs.begin(), costs.end());

        int ans = 0;

        // Purchase the cheapest ice creams first.
        for (int cost : costs) {

            // Stop if we cannot afford the current ice cream.
            if (cost > coins) {
                break;
            }

            // Purchase this ice cream.
            coins -= cost;
            ans++;
        }

        return ans;
    }
};
