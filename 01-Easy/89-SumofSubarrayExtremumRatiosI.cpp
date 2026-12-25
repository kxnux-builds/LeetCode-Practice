/*
Problem: Sum of Subarray Extremum Ratios I
Link: https://leetcode.com/problems/sum-of-subarray-extremum-ratios-i/description/
Difficulty: Easy
Topic: Array / Brute Force / Subarray

Problem Statement:
You are given an integer array nums.

For every non-empty subarray:
- mx represents the maximum element.
- mn represents the minimum element.

The extremum ratio of a subarray is defined as:

    mx / mn

Division must be performed exactly without rounding.

Return the sum of the extremum ratios of all subarrays.

Example 1:
Input: nums = [1,3,2]
Output: 10.50000

Explanation:
[1]       -> 1 / 1 = 1
[1,3]     -> 3 / 1 = 3
[1,3,2]   -> 3 / 1 = 3
[3]       -> 3 / 3 = 1
[3,2]     -> 3 / 2 = 1.5
[2]       -> 2 / 2 = 1

Total = 10.5

Example 2:
Input: nums = [3,7]
Output: 4.33333

Example 3:
Input: nums = [6,6,6,6,6]
Output: 15.00000

Approach (Brute Force / Running Minimum and Maximum):
1. Use an outer loop to select the starting index i.
2. Initialize mx and mn with nums[i].
3. Use an inner loop to extend the subarray from index i.
4. Update the maximum and minimum for every new element.
5. Calculate the ratio using floating-point division:

   ratio = (double)mx / mn

6. Add the ratio to the answer.
7. Return the final sum.

Time Complexity: O(n²)
Space Complexity: O(1)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    double extremumRatioSum(vector<int>& nums) {
        int n = nums.size();

        double ans = 0.0;

        for (int i = 0; i < n; i++) {

            int mx = nums[i];
            int mn = nums[i];

            for (int j = i; j < n; j++) {

                mx = max(mx, nums[j]);
                mn = min(mn, nums[j]);

                ans += (double)mx / mn;
            }
        }

        return ans;
    }
};