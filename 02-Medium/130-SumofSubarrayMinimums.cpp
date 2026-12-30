/*
Problem: Sum of Subarray Minimums
Link: https://leetcode.com/problems/sum-of-subarray-minimums/description/
Difficulty: Medium
Topic: Array, Stack, Monotonic Stack, Dynamic Programming

Problem Statement:
Given an integer array arr, find the sum of the minimum
element of every possible non-empty contiguous subarray.

Return the answer modulo 10^9 + 7.

Example 1:
Input: arr = [3,1,2,4]
Output: 17

Explanation:
Subarrays:
[3]       -> 3
[1]       -> 1
[2]       -> 2
[4]       -> 4
[3,1]     -> 1
[1,2]     -> 1
[2,4]     -> 2
[3,1,2]   -> 1
[1,2,4]   -> 1
[3,1,2,4] -> 1

Total = 17

Example 2:
Input: arr = [11,81,94,43,3]
Output: 444

Approach (Monotonic Stack - Contribution Technique):

Instead of generating every subarray, calculate how many
subarrays consider each element as their minimum.

For every index i, find:

1. Previous Smaller Element (PSE):
   Nearest index on the left having a value strictly
   smaller than arr[i].

2. Next Smaller or Equal Element (NSE):
   Nearest index on the right having a value smaller
   than or equal to arr[i].

3. Calculate:
   left  = i - PSE[i]
   right = NSE[i] - i

4. Number of subarrays where arr[i] is the minimum:
   left * right

5. Contribution of arr[i]:
   arr[i] * left * right

6. Add all contributions and take modulo 10^9 + 7.

Why different comparisons?

For PSE, pop while arr[top] >= arr[i].
For NSE, pop while arr[top] > arr[i].

This handles duplicate elements without counting
the same subarray more than once.

Time Complexity: O(n)
- Two traversals of the array.
- Each element is pushed and popped at most once.

Space Complexity: O(n)
- Two arrays and a monotonic stack.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int sumSubarrayMins(vector<int>& arr) {

        const int MOD = 1e9 + 7;

        int n = arr.size();

        vector<int> left(n);
        vector<int> right(n);

        stack<int> st;

        // Step 1: Find Previous Smaller Element.
        for (int i = 0; i < n; i++) {

            while (!st.empty() && arr[st.top()] >= arr[i]) {
                st.pop();
            }

            left[i] = st.empty() ? i + 1 : i - st.top();

            st.push(i);
        }

        // Clear stack for the next traversal.
        while (!st.empty()) {
            st.pop();
        }

        // Step 2: Find Next Smaller or Equal Element.
        for (int i = n - 1; i >= 0; i--) {

            while (!st.empty() && arr[st.top()] > arr[i]) {
                st.pop();
            }

            right[i] = st.empty() ? n - i : st.top() - i;

            st.push(i);
        }

        // Step 3: Calculate total contribution.
        long long ans = 0;

        for (int i = 0; i < n; i++) {

            long long contribution =
                1LL * arr[i] * left[i] * right[i];

            ans = (ans + contribution) % MOD;
        }

        return ans;
    }
};
