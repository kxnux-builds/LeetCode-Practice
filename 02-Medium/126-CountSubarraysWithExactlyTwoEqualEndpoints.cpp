/*
Problem: Count Subarrays With Exactly Two Equal Endpoints
Link: https://leetcode.com/problems/count-subarrays-with-exactly-two-equal-endpoints/description/
Difficulty: Medium
Topic: Array / Hash Set / Hash Map

Problem Statement:
You are given an integer array nums.

A subarray is valid if:
1. Its first and last elements are equal.
2. That element occurs exactly twice in the subarray.

Return the total number of valid subarrays.

Example 1:
Input: nums = [1,2,1,2,1]
Output: 3

Explanation:
Valid subarrays are:
[1,2,1] at indices [0,2]
[2,1,2] at indices [1,3]
[1,2,1] at indices [2,4]

Example 2:
Input: nums = [2,2,2]
Output: 2

Explanation:
Valid subarrays are:
[2,2] at indices [0,1]
[2,2] at indices [1,2]

Example 3:
Input: nums = [1,2,3]
Output: 0

Explanation:
There are no subarrays whose endpoints are equal.

Approach (Hash Set):
1. Create an unordered_set to store elements already visited.
2. Traverse the array from left to right.
3. If the current element has appeared before:
   - It forms exactly one valid subarray with its
     previous occurrence.
   - Increase the answer by 1.
4. Otherwise, insert the element into the set.
5. Return the total count.

Why does this work?
For an element appearing f times, only consecutive
occurrences can form valid subarrays.
Therefore, it contributes exactly f - 1 valid subarrays.

Time Complexity: O(n) average
Space Complexity: O(n)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long countSubarrays(vector<int>& nums) {
        unordered_set<int> seen;
        long long ans = 0;

        for (int num : nums) {
            if (seen.count(num)) {
                ans++;
            }
            else {
                seen.insert(num);
            }
        }

        return ans;
    }
};