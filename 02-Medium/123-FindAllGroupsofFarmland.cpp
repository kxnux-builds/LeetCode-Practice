/*
Problem: Find All Groups of Farmland
Link: https://leetcode.com/problems/find-all-groups-of-farmland/description/
Difficulty: Medium
Topic: Array / Matrix / DFS / Simulation

Problem Statement:
You are given an m x n binary matrix land.

1 represents farmland.
0 represents forested land.

Each group of farmland forms a rectangle.
No two different groups are adjacent horizontally or vertically.

Find the top-left and bottom-right coordinates of every
farmland group.

Return a 2D vector where each group is represented as:

[r1, c1, r2, c2]

Example 1:
Input: land = [[1,0,0],
               [0,1,1],
               [0,1,1]]

Output: [[0,0,0,0],[1,1,2,2]]

Example 2:
Input: land = [[1,1],
               [1,1]]

Output: [[0,0,1,1]]

Example 3:
Input: land = [[0]]

Output: []

Explanation:
Every farmland group is rectangular.
We can find its top-left corner and then determine
its bottom-right corner.

Approach (Matrix Traversal):
1. Traverse the entire matrix.
2. Whenever land[i][j] == 1, we have found the
   top-left corner of a new farmland group.
3. Move downward along the first column of the group
   to find its bottom row.
4. Move rightward along the first row of the group
   to find its rightmost column.
5. Store [i, j, bottomRow, rightCol] in the answer.
6. Continue traversing the matrix.

Time Complexity: O(m * n)
Space Complexity: O(1) auxiliary space
(excluding the output vector).
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size();
        int n = land[0].size();

        vector<vector<int>> ans;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                if (land[i][j] == 1) {

                    int bottomRow = i;
                    int rightCol = j;

                    // Find the bottom-right row.
                    while (bottomRow + 1 < m &&
                           land[bottomRow + 1][j] == 1) {
                        bottomRow++;
                    }

                    // Find the bottom-right column.
                    while (rightCol + 1 < n &&
                           land[i][rightCol + 1] == 1) {
                        rightCol++;
                    }

                    // Store the rectangle coordinates.
                    ans.push_back({
                        i, j, bottomRow, rightCol
                    });
                }
            }
        }

        return ans;
    }
};