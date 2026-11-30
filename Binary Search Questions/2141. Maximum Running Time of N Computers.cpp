class Solution {
public:
    typedef long long ll;

    // Checks whether n computers can run simultaneously
    // for the given 'time' using the available batteries.
    bool possibleToRun(int n, vector<int>& batteries, ll time) {

        // Total battery energy required for n computers
        // to run for 'time' minutes.
        ll target_mins = n * time;

        // Each battery can contribute at most 'time' minutes
        // towards this target, so we take min(time, battery capacity).
        for (auto& t : batteries) {
            target_mins -= min<ll>(time, t);

            // If the required energy has been fulfilled,
            // the given running time is feasible.
            if (target_mins <= 0) {
                return true;
            }
        }

        // Not enough total usable battery energy.
        return false;
    }

    long long maxRunTime(int n, vector<int>& batteries) {

        // Minimum possible candidate running time.
        ll l = 0;

        // Calculate the total battery capacity available.
        ll total = 0;
        for (auto& t : batteries) {
            total += t;
        }

        // A maximum running time cannot exceed
        // the total battery capacity divided among n computers.
        ll r = total / n;

        // Stores the maximum feasible running time found so far.
        ll ans = 0;

        // Binary search on the answer (running time).
        while (l <= r) {

            // Find the middle running time of the current range.
            ll m = l + (r - l) / 2;

            // Check if all computers can run for m minutes.
            if (possibleToRun(n, batteries, m)) {

                // m is feasible, so store it as a potential answer.
                ans = m;

                // Try to find a larger feasible running time.
                l = m + 1;
            }
            else {

                // m is not feasible, so search for a smaller time.
                r = m - 1;
            }
        }

        // Return the maximum feasible running time.
        return ans;
    }
};