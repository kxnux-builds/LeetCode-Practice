/*
Problem: Sum of Subarray Ranges
Link: https://leetcode.com/problems/sum-of-subarray-ranges/description/
Difficulty: Medium
Topic: Array / Stack / Monotonic Stack

Problem Statement:
You are given an integer array nums.

The range of a subarray is the difference between its
maximum and minimum elements.

Return the sum of the ranges of all non-empty subarrays.

Example 1:
Input: nums = [1,2,3]
Output: 4

Explanation:
[1]       -> 0
[2]       -> 0
[3]       -> 0
[1,2]     -> 1
[2,3]     -> 1
[1,2,3]   -> 2

Total = 4

Example 2:
Input: nums = [1,3,3]
Output: 4

Example 3:
Input: nums = [4,-2,-3,4,1]
Output: 59

Approach (Monotonic Stack):
1. We know that:

   Sum of Ranges = Sum of Subarray Maximums
                   - Sum of Subarray Minimums

2. Calculate the contribution of every element as a maximum:
   - Find the previous greater element.
   - Find the next greater-or-equal element.
   - Calculate the number of subarrays where the current
     element is the maximum.

3. Calculate the contribution of every element as a minimum:
   - Find the previous smaller element.
   - Find the next smaller-or-equal element.
   - Calculate the number of subarrays where the current
     element is the minimum.

4. For each element at index i:

   Contribution = nums[i] * leftChoices * rightChoices

   Where:
   leftChoices = i - previousBoundary
   rightChoices = nextBoundary - i

5. Subtract the total minimum contribution from the
   total maximum contribution.

Time Complexity: O(n)
Space Complexity: O(n)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();

        long long maxSum = 0;
        long long minSum = 0;

        stack<int> st;

        // Calculate contribution as maximum.
        for (int i = 0; i <= n; i++) {

            while (!st.empty() &&
                   (i == n || nums[st.top()] <= nums[i])) {

                int mid = st.top();
                st.pop();

                int left = st.empty() ? -1 : st.top();
                int right = i;

                long long leftChoices = mid - left;
                long long rightChoices = right - mid;

                maxSum += 1LL * nums[mid] *
                          leftChoices * rightChoices;
            }

            st.push(i);
        }

        // Clear the stack.
        while (!st.empty()) {
            st.pop();
        }

        // Calculate contribution as minimum.
        for (int i = 0; i <= n; i++) {

            while (!st.empty() &&
                   (i == n || nums[st.top()] >= nums[i])) {

                int mid = st.top();
                st.pop();

                int left = st.empty() ? -1 : st.top();
                int right = i;

                long long leftChoices = mid - left;
                long long rightChoices = right - mid;

                minSum += 1LL * nums[mid] *
                          leftChoices * rightChoices;
            }

            st.push(i);
        }

        return maxSum - minSum;
    }
};