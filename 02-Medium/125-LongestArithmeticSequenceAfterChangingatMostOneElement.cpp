/*
Problem: Longest Arithmetic Sequence After Changing at Most One Element
Link: https://leetcode.com/problems/longest-arithmetic-sequence-after-changing-at-most-one-element/description/
Difficulty: Medium
Topic: Array / Dynamic Programming / Prefix-Suffix

Problem Statement:
You are given an integer array nums.

A subarray is arithmetic if the difference between every
pair of consecutive elements is constant.

You can replace at most one element in nums with any integer.

Return the maximum length of an arithmetic subarray that
can be obtained after at most one replacement.

Example 1:
Input: nums = [9,7,5,10,1]
Output: 5

Explanation:
Replace nums[3] = 10 with 3.
The array becomes [9,7,5,3,1].
The common difference is -2.

Example 2:
Input: nums = [1,2,6,7]
Output: 3

Explanation:
Replace nums[0] = 1 with -2.
The subarray [-2,2,6] has a common difference of 4.

Approach (Prefix and Suffix DP):
1. Create two DP arrays:
   - left[i]: Length of the longest arithmetic subarray
     ending at index i.
   - right[i]: Length of the longest arithmetic subarray
     starting at index i.

2. Also maintain:
   - leftDiff[i]: Common difference of the left subarray.
   - rightDiff[i]: Common difference of the right subarray.

3. Calculate left[] from left to right and right[]
   from right to left.

4. Initially, find the longest arithmetic subarray
   without replacement.

5. Since at most one replacement is allowed, we can
   extend an existing arithmetic subarray by one element.

6. Try replacing every interior element:
   - Calculate the required common difference:
     d = (nums[i+1] - nums[i-1]) / 2
   - The difference must be an integer.
   - Check whether the left and right arithmetic
     subarrays can connect using this difference.
   - Update the answer by joining compatible sides.

7. Return the maximum length.

Time Complexity: O(n)
Space Complexity: O(n)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n, 1);
        vector<int> right(n, 1);

        vector<int> leftDiff(n, 0);
        vector<int> rightDiff(n, 0);

        // Calculate longest arithmetic subarrays ending at i.
        for (int i = 1; i < n; i++) {
            int diff = nums[i] - nums[i - 1];

            leftDiff[i] = diff;

            if (i > 1 && diff == leftDiff[i - 1]) {
                left[i] = left[i - 1] + 1;
            }
            else {
                left[i] = 2;
            }
        }

        // Calculate longest arithmetic subarrays starting at i.
        for (int i = n - 2; i >= 0; i--) {
            int diff = nums[i + 1] - nums[i];

            rightDiff[i] = diff;

            if (i < n - 2 && diff == rightDiff[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
            else {
                right[i] = 2;
            }
        }

        int ans = 2;

        // Consider subarrays without replacement.
        for (int len : left) {
            ans = max(ans, len);
        }

        // At most one replacement can extend a valid
        // arithmetic subarray by one element.
        ans = min(n, ans + 1);

        // Try replacing each interior element.
        for (int i = 1; i < n - 1; i++) {

            int difference = nums[i + 1] - nums[i - 1];

            // The replacement value must be an integer.
            if (difference % 2 != 0) {
                continue;
            }

            int d = difference / 2;

            bool leftOK = (left[i - 1] == 1 ||
                           leftDiff[i - 1] == d);

            bool rightOK = (right[i + 1] == 1 ||
                            rightDiff[i + 1] == d);

            // Extend the arithmetic subarray on the left.
            if (leftOK) {
                ans = max(ans, left[i - 1] + 2);
            }

            // Extend the arithmetic subarray on the right.
            if (rightOK) {
                ans = max(ans, right[i + 1] + 2);
            }

            // Connect both arithmetic subarrays.
            if (leftOK && rightOK) {
                ans = max(ans,
                          left[i - 1] + right[i + 1] + 1);
            }
        }

        return ans;
    }
};