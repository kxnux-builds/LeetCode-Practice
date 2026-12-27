/*
Problem: Maximum Score With Switching and Decay Penalties I
Link: https://leetcode.com/problems/maximum-score-with-switching-and-decay-penalties-i/description/
Difficulty: Medium
Topic: Dynamic Programming / 2D DP / State Optimization

Problem Statement:
You are given:
- A 2D integer array events of size n x 3.
- A 3 x 3 matrix transitionCost.
- An integer array decay of length 3.

At every step i, you must occupy exactly one of three states:
0, 1, or 2.

Occupying state s at step i earns events[i][s] points.

The first state is free to choose.

For every subsequent step:
1. If you switch to a different state, pay:
   transitionCost[prev][cur]

2. If you remain in the same state, pay:
   decay[cur] * k

   Where k is the length of the consecutive streak
   in the current state before the present step.

Return the maximum possible score.

Example 1:
Input: events = [[9,2,1],[8,3,1],[2,7,1],[9,2,1]],
       transitionCost = [[0,1,6],[1,0,6],[6,6,0]],
       decay = [4,1,1]

Output: 27

Explanation:
Choose states [0,0,1,0].

Step 0: Earn 9.
Step 1: Earn 8 - 4 = 4.
Step 2: Earn 7 - 1 = 6.
Step 3: Earn 9 - 1 = 8.

Total = 9 + 4 + 6 + 8 = 27.

Example 2:
Input: events = [[5,1,1],[1,8,1],[5,1,1]],
       transitionCost = [[0,2,9],[9,0,9],[9,9,0]],
       decay = [1,1,1]

Output: 11

Explanation:
Choose states [0,1,1].

Earn:
5 + (8 - 2) + (1 - 1) = 11.

Approach (Dynamic Programming):
1. Maintain dp[state][length]:
   Maximum score after processing the current step,
   ending in the given state with the given streak length.

2. Initialize the first step:
   dp[s][1] = events[0][s].

3. For every subsequent step i, consider two possibilities:

   A. Switching states:
      - Find the maximum previous score among the
        other two states.
      - Subtract the corresponding transition cost.
      - Add events[i][s].
      - The new streak length becomes 1.

   B. Staying in the same state:
      - If the previous streak length is k,
        subtract decay[s] * k.
      - Add events[i][s].
      - The new streak length becomes k + 1.

4. Use a temporary DP table for every step so that
   transitions use only previous-step states.

5. Return the maximum score among all final states.

Time Complexity: O(n²)
Space Complexity: O(n)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long maximumScore(vector<vector<int>>& events,
                           vector<vector<int>>& transitionCost,
                           vector<int>& decay) {

        int n = events.size();

        const long long NEG = LLONG_MIN / 4;

        // dp[state][streak length]
        vector<vector<long long>> dp(
            3, vector<long long>(n + 1, NEG)
        );

        // First step: choosing any state is free.
        for (int s = 0; s < 3; s++) {
            dp[s][1] = events[0][s];
        }

        for (int i = 1; i < n; i++) {

            vector<vector<long long>> nextDP(
                3, vector<long long>(n + 1, NEG)
            );

            for (int s = 0; s < 3; s++) {

                // Case 1: Switch to another state.
                long long bestSwitch = NEG;

                for (int prev = 0; prev < 3; prev++) {

                    if (prev == s) {
                        continue;
                    }

                    long long bestPrevious = NEG;

                    for (int len = 1; len <= i; len++) {
                        bestPrevious = max(
                            bestPrevious,
                            dp[prev][len]
                        );
                    }

                    if (bestPrevious != NEG) {
                        bestSwitch = max(
                            bestSwitch,
                            bestPrevious - transitionCost[prev][s]
                        );
                    }
                }

                if (bestSwitch != NEG) {
                    nextDP[s][1] =
                        bestSwitch + events[i][s];
                }

                // Case 2: Stay in the same state.
                for (int len = 1; len <= i; len++) {

                    if (dp[s][len] == NEG) {
                        continue;
                    }

                    long long currentScore =
                        dp[s][len]
                        + events[i][s]
                        - 1LL * decay[s] * len;

                    nextDP[s][len + 1] = max(
                        nextDP[s][len + 1],
                        currentScore
                    );
                }
            }

            dp = move(nextDP);
        }

        // Find the maximum final score.
        long long ans = NEG;

        for (int s = 0; s < 3; s++) {
            for (int len = 1; len <= n; len++) {
                ans = max(ans, dp[s][len]);
            }
        }

        return ans;
    }
};