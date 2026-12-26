
class Solution {
public:
    int flipLights(int n, int m) {

        // INTUITION:
        //
        // Initially, all bulbs are ON.
        //
        // We have 4 buttons, each performing a different operation.
        //
        // Important observation:
        // Pressing the same button twice cancels its effect.
        // Therefore, only the parity (odd or even number of presses)
        // of each button matters.
        //
        // So, instead of simulating all m presses, we can directly
        // calculate the number of distinct possible configurations.
        //
        // Although 4 buttons give 2^4 = 16 possible combinations
        // of odd/even presses, some combinations produce identical
        // configurations. Hence, at most 8 distinct configurations
        // are possible.
        //
        // The answer depends only on n and m.


        // CASE 1:
        // If there are no presses, all bulbs remain ON.
        // Therefore, only 1 configuration is possible.
        if (m == 0 || n == 0) return 1;


        // CASE 2:
        // If there is only one bulb, its only possible states are:
        // ON or OFF.
        // Therefore, 2 configurations are possible.
        if (n == 1) return 2;


        // CASE 3:
        // If there are two bulbs:
        //
        // With exactly 1 press, we can get 3 configurations:
        // [OFF, OFF], [ON, OFF], [OFF, ON].
        //
        // With 2 or more presses, all 4 configurations
        // become possible.
        if (n == 2) return m == 1 ? 3 : 4;


        // CASE 4:
        // If there are at least 3 bulbs and exactly 1 press,
        // each of the 4 buttons produces a distinct configuration.
        // Therefore, answer = 4.
        if (m == 1) return 4;


        // CASE 5:
        // If there are at least 3 bulbs:
        //
        // With exactly 2 presses, 7 distinct configurations
        // are possible.
        //
        // With 3 or more presses, all 8 distinct configurations
        // become possible.
        return m == 2 ? 7 : 8;
    }
};


// TIME COMPLEXITY: O(1)
// Only a fixed number of conditional checks are performed.
// We do not simulate the button presses.
//
// SPACE COMPLEXITY: O(1)
// No additional data structures are used.
