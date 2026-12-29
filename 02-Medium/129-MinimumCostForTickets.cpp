/*
Problem: 983. Minimum Cost For Tickets
Link: https://leetcode.com/problems/minimum-cost-for-tickets/description/
Difficulty: Medium
Topic: Array, Dynamic Programming

Problem Statement:
We are given an array days representing the days on which
we need to travel.

We can buy three types of passes:
1. 1-day pass  -> costs[0]
2. 7-day pass  -> costs[1]
3. 30-day pass -> costs[2]

Each pass covers consecutive calendar days.

Return the minimum total cost required to cover all travel days.

Example 1:
Input:
days = [1,4,6,7,8,20]
costs = [2,7,15]

Output: 11

Example 2:
Input:
days = [1,2,3,4,5,6,7,8,9,10,30,31]
costs = [2,7,15]

Output: 17

Explanation:
We use Dynamic Programming to calculate the minimum
cost required to travel up to each day.

Approach (Bottom-Up Dynamic Programming):

1. Create a boolean array to mark the travel days.
2. Create a DP array where:
   dp[i] = minimum cost required to travel up to day i.

3. Iterate through every day from 1 to the last travel day.

4. If the current day is not a travel day:
   dp[i] = dp[i - 1]

5. Otherwise, consider three choices:

   Buy a 1-day pass:
   dp[i - 1] + costs[0]

   Buy a 7-day pass:
   dp[max(0, i - 7)] + costs[1]

   Buy a 30-day pass:
   dp[max(0, i - 30)] + costs[2]

6. Take the minimum of these three choices.

7. Return dp[lastDay].

Time Complexity: O(365) = O(1)
Space Complexity: O(365) = O(1)

Since the maximum travel day is 365.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int mincostTickets(vector<int>& days, vector<int>& costs) {

        int lastDay = days.back();

        // Mark all travel days.
        vector<bool> travel(lastDay + 1, false);

        for (int day : days) {
            travel[day] = true;
        }

        // dp[i] = minimum cost up to day i.
        vector<int> dp(lastDay + 1, 0);

        for (int i = 1; i <= lastDay; i++) {

            // No travel required on this day.
            if (!travel[i]) {
                dp[i] = dp[i - 1];
            }
            else {

                // Option 1: Buy a 1-day pass.
                int oneDay = dp[i - 1] + costs[0];

                // Option 2: Buy a 7-day pass.
                int sevenDays = dp[max(0, i - 7)] + costs[1];

                // Option 3: Buy a 30-day pass.
                int thirtyDays = dp[max(0, i - 30)] + costs[2];

                // Choose the minimum cost.
                dp[i] = min({oneDay, sevenDays, thirtyDays});
            }
        }

        return dp[lastDay];
    }
};