/*
Problem: Longest Non-Decreasing Subarray After Replacing at Most One Element
Link: https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/description/
Difficulty: Medium
Topic: Array / Dynamic Programming / Prefix-Suffix

Problem Statement:
You are given an integer array nums.

You can replace at most one element in the array with any
integer value of your choice.

Return the length of the longest non-decreasing subarray
that can be obtained after at most one replacement.

A subarray is non-decreasing if every element is greater
than or equal to its previous element.

Example 1:
Input: nums = [1,2,3,1,2]
Output: 4

Explanation:
Replace nums[3] = 1 with 3.
The array becomes [1,2,3,3,2].
The longest non-decreasing subarray is [1,2,3,3].

Example 2:
Input: nums = [2,2,2,2,2]
Output: 5

Explanation:
The entire array is already non-decreasing.

Approach (Prefix and Suffix DP):
1. Create two arrays:
   - left[i]: Longest non-decreasing subarray ending at i.
   - right[i]: Longest non-decreasing subarray starting at i.

2. Calculate left[] from left to right:
   If nums[i] >= nums[i-1]:
       left[i] = left[i-1] + 1

3. Calculate right[] from right to left:
   If nums[i] <= nums[i+1]:
       right[i] = right[i+1] + 1

4. Initially, consider the maximum value in left[].

5. Try replacing every element nums[i]:
   - Extend the left subarray: left[i-1] + 1.
   - Extend the right subarray: right[i+1] + 1.
   - Join both sides if nums[i-1] <= nums[i+1]:
     left[i-1] + 1 + right[i+1].

6. Return the maximum length.

Time Complexity: O(n)
Space Complexity: O(n)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n, 1);
        vector<int> right(n, 1);

        // Calculate non-decreasing subarray lengths from left.
        for (int i = 1; i < n; i++) {
            if (nums[i] >= nums[i - 1]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // Calculate non-decreasing subarray lengths from right.
        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 1;

        // Consider subarrays without replacement.
        for (int len : left) {
            ans = max(ans, len);
        }

        // Try replacing each element once.
        for (int i = 0; i < n; i++) {
            int a = (i > 0) ? left[i - 1] : 0;
            int b = (i < n - 1) ? right[i + 1] : 0;

            // Try joining both sides.
            if (i > 0 && i < n - 1 &&
                nums[i - 1] > nums[i + 1]) {

                ans = max(ans, max(a + 1, b + 1));
            }
            else {
                ans = max(ans, a + b + 1);
            }
        }

        return ans;
    }
};