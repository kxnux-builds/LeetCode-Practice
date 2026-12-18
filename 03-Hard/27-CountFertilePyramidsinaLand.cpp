/*
Problem: Count Fertile Pyramids in a Land
Link: https://leetcode.com/problems/count-fertile-pyramids-in-a-land/description/
Difficulty: Hard
Topic: Dynamic Programming / Matrix

Problem Statement:
You are given an m x n binary matrix grid.

1 represents fertile land.
0 represents barren land.

A pyramidal plot:
- Has a topmost cell called the apex.
- Expands downward, increasing its width by one cell
  on both sides in every new row.
- All cells inside the pyramid must be fertile.

An inverse pyramidal plot:
- Has a bottommost cell called the apex.
- Expands upward, increasing its width by one cell
  on both sides in every new row.
- All cells inside the pyramid must be fertile.

A valid pyramid must contain more than one cell.

Return the total number of pyramidal and inverse
pyramidal plots.

Example 1:
Input: grid = [[0,1,1,0],
               [1,1,1,1]]
Output: 2

Example 2:
Input: grid = [[1,1,1],
               [1,1,1]]
Output: 2

Example 3:
Input: grid = [[1,1,1,1,0],
               [1,1,1,1,1],
               [1,1,1,1,1],
               [0,1,0,0,1]]
Output: 13

Explanation:
For each fertile cell, calculate the maximum height of
a pyramid having that cell as its apex.

Every possible height greater than 1 represents one
valid pyramid.

Approach (Dynamic Programming):
1. Create a DP matrix to store the maximum pyramid height
   possible with each cell as its apex.

2. Count normal pyramids:
   - Traverse the grid from bottom to top.
   - If grid[i][j] == 0, set dp[i][j] = -1.
   - Boundary cells cannot form larger pyramids, so
     their DP value is 0.
   - Otherwise, calculate:

     dp[i][j] = 1 + min(
         dp[i+1][j-1],
         dp[i+1][j],
         dp[i+1][j+1]
     )

   - Add dp[i][j] to the answer.

3. Count inverse pyramids:
   - Traverse the grid from top to bottom.
   - Use the same recurrence, but check the row above:

     dp[i][j] = 1 + min(
         dp[i-1][j-1],
         dp[i-1][j],
         dp[i-1][j+1]
     )

   - Add dp[i][j] to the answer.

4. Return the total count.

Time Complexity: O(m * n)
Space Complexity: O(m * n)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        vector<vector<int>> dp(m, vector<int>(n, 0));

        int ans = 0;

        // Count normal pyramids (top apex).
        for (int i = m - 1; i >= 0; i--) {
            for (int j = 0; j < n; j++) {

                if (grid[i][j] == 0) {
                    dp[i][j] = -1;
                }
                else if (i == m - 1 || j == 0 || j == n - 1) {
                    dp[i][j] = 0;
                }
                else {
                    dp[i][j] = 1 + min({
                        dp[i + 1][j - 1],
                        dp[i + 1][j],
                        dp[i + 1][j + 1]
                    });

                    ans += dp[i][j];
                }
            }
        }

        // Count inverse pyramids (bottom apex).
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                if (grid[i][j] == 0) {
                    dp[i][j] = -1;
                }
                else if (i == 0 || j == 0 || j == n - 1) {
                    dp[i][j] = 0;
                }
                else {
                    dp[i][j] = 1 + min({
                        dp[i - 1][j - 1],
                        dp[i - 1][j],
                        dp[i - 1][j + 1]
                    });

                    ans += dp[i][j];
                }
            }
        }

        return ans;
    }
};