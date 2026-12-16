/*
Problem: Maximum Product of Three Elements After One Replacement
Link: https://leetcode.com/problems/maximum-product-of-three-elements-after-one-replacement/description/
Difficulty: Medium
Topic: Array / Greedy / Math

Problem Statement:
You are given an integer array nums.

You must replace exactly one element in the array with any
integer value in the range [-10^5, 10^5].

After performing this replacement, determine the maximum
possible product of any three elements at distinct indices.

Return the maximum achievable product.

Example 1:
Input: nums = [-5,7,0]
Output: 3500000

Explanation:
Replace 0 with -100000.
Product = (-5) * 7 * (-100000) = 3500000.

Example 2:
Input: nums = [-4,-2,-1,-3]
Output: 1200000

Explanation:
Replace -2 with 100000.
Product = (-4) * 100000 * (-3) = 1200000.

Example 3:
Input: nums = [0,10,0]
Output: 0

Explanation:
There will always be at least one zero among the
three selected elements, so the maximum product is 0.

Approach (Greedy):
1. Since we can replace exactly one element with any value
   between -100000 and 100000, we can use the replacement
   as the third factor.
2. Find the two elements having the largest absolute values.
3. Their product has the maximum possible absolute value.
4. Choose either 100000 or -100000 as the replacement
   to make the final product non-negative.
5. Multiply the two largest absolute values by 100000.
6. Use long long to prevent integer overflow.

Time Complexity: O(n)
Space Complexity: O(1)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long first = 0;
        long long second = 0;

        for (int num : nums) {
            long long value = abs((long long)num);

            if (value > first) {
                second = first;
                first = value;
            }
            else if (value > second) {
                second = value;
            }
        }

        return first * second * 100000LL;
    }
};