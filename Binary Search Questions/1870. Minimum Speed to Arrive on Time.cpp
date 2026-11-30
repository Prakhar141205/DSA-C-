class Solution {
public:
    // Calculates the total travel time for a given speed.
    // For all segments except the last, we must round the time up
    // to the next integer because we can only depart at integer hours.
    // The last segment does not require rounding.
    double possibleSpeed(vector<int>& dist, int speed) {
        double t = 0.0;

        // Calculate time for all segments except the last one.
        // ceil() is required because we must wait until the next
        // integer hour before starting the next train segment.
        for (int i = 0; i < dist.size() - 1; i++) {
            double z = (double)dist[i] / (double)speed;
            t += ceil(z);
        }

        // The last segment can be completed without rounding up.
        return t += dist[dist.size() - 1] / (double)speed;
    }

    int minSpeedOnTime(vector<int>& dist, double hour) {
        int n = dist.size();

        // Binary search over the possible train speeds.
        // 1 is the minimum possible speed and 1e7 is the upper bound.
        int l = 0, r = 1e7;
        int ans = -1;

        while (l <= r) {
            // Find the middle speed of the current search range.
            int m = l + (r - l) / 2;

            // If this speed allows us to reach within the given hour,
            // it is a valid answer. Try to find a smaller speed.
            if (possibleSpeed(dist, m) <= hour) {
                ans = m;
                r = m - 1;
            }
            // If the time exceeds the deadline, we need a higher speed.
            else {
                l = m + 1;
            }
        }

        // Return the minimum valid speed, or -1 if none was found.
        return ans;
    }
};

class Solution {
public:
    double possibleSpeed(vector<int>& dist, int speed) {
        double t = 0.0;

        // Round up the time for all intermediate train rides.
        for (int i = 0; i < dist.size() - 1; i++) {
            t += (dist[i] + speed - 1) / speed;
        }

        // The final ride does not require rounding up.
        t += (double)dist.back() / speed;

        return t;
    }

    int minSpeedOnTime(vector<int>& dist, double hour) {
        int l = 1, r = 1e7;
        int ans = -1;

        while (l <= r) {
            int m = l + (r - l) / 2;

            if (possibleSpeed(dist, m) <= hour) {
                ans = m;
                r = m - 1;
            } else {
                l = m + 1;
            }
        }

        return ans;
    }
};