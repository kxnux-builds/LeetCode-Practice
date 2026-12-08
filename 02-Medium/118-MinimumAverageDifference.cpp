/*
Problem: Minimum Average Difference
Link: https://leetcode.com/problems/minimum-average-difference/description/
Difficulty: Medium
Topic: Array / Prefix Sum

Problem Statement:
You are given a 0-indexed integer array nums.

For every index i, calculate the absolute difference between:
1. The average of the first i + 1 elements.
2. The average of the remaining elements.

Both averages must be rounded down using integer division.

If no elements remain after index i, the second average is 0.

Return the index having the minimum average difference.
If multiple indices have the same minimum difference,
return the smallest index.

Example 1:
Input: nums = [2,5,3,9,5,3]
Output: 3

Example 2:
Input: nums = [0]
Output: 0

Explanation:
For nums = [2,5,3,9,5,3]:

At index 0:
Left average = 2 / 1 = 2
Right average = 25 / 5 = 5
Difference = |2 - 5| = 3

At index 1:
Left average = 7 / 2 = 3
Right average = 20 / 4 = 5
Difference = 2

At index 2:
Left average = 10 / 3 = 3
Right average = 17 / 3 = 5
Difference = 2

At index 3:
Left average = 19 / 4 = 4
Right average = 8 / 2 = 4
Difference = 0

The minimum difference is 0 at index 3.

Approach (Prefix Sum):
1. Calculate the total sum of the array.
2. Maintain two variables: leftSum and rightSum.
3. Initially, leftSum = 0 and rightSum = total sum.
4. Traverse the array:
   - Add the current element to leftSum.
   - Subtract the current element from rightSum.
   - Calculate both averages using integer division.
   - Calculate their absolute difference.
5. If the difference is smaller than the minimum difference,
   update the minimum difference and answer index.
6. Return the answer.

Time Complexity: O(n)
Space Complexity: O(1)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();

        long long leftSum = 0;
        long long rightSum = 0;

        for (int num : nums) {
            rightSum += num;
        }

        long long minDiff = LLONG_MAX;
        int answer = 0;

        for (int i = 0; i < n; i++) {
            leftSum += nums[i];
            rightSum -= nums[i];

            long long leftAvg = leftSum / (i + 1);

            long long rightAvg = 0;

            if (i != n - 1) {
                rightAvg = rightSum / (n - i - 1);
            }

            long long diff = abs(leftAvg - rightAvg);

            if (diff < minDiff) {
                minDiff = diff;
                answer = i;
            }
        }

        return answer;
    }
};