/*
Problem: Next Greater Element I
Link: https://leetcode.com/problems/next-greater-element-i/description/
Difficulty: Easy
Topic: Array / Stack / Hash Map / Monotonic Stack

Problem Statement:
You are given two distinct integer arrays nums1 and nums2,
where nums1 is a subset of nums2.

For every element in nums1, find its next greater element
in nums2.

The next greater element of a number is the first number
greater than it that appears to its right.

If no greater element exists, return -1 for that element.

Example 1:
Input: nums1 = [4,1,2], nums2 = [1,3,4,2]
Output: [-1,3,-1]

Example 2:
Input: nums1 = [2,4], nums2 = [1,2,3,4]
Output: [3,-1]

Explanation:
For nums2 = [1,3,4,2]:
- Next greater element of 1 is 3.
- Next greater element of 3 is 4.
- Next greater element of 4 is -1.
- Next greater element of 2 is -1.

Approach (Monotonic Stack + Hash Map):
1. Create an unordered_map to store the next greater element
   of each number.
2. Create a stack to maintain elements in decreasing order.
3. Traverse nums2 from left to right.
4. If the current element is greater than the stack top:
   - Pop the smaller element.
   - Store the current element as its next greater element.
5. Push the current element into the stack.
6. Elements remaining in the stack have no next greater
   element, so their answer remains -1.
7. Traverse nums1 and retrieve answers from the hash map.

Time Complexity: O(n + m)
Space Complexity: O(n + m)

Where n = nums2.size() and m = nums1.size().
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1,
                                   vector<int>& nums2) {

        unordered_map<int, int> nextGreater;
        stack<int> st;

        // Find next greater elements in nums2.
        for (int num : nums2) {

            while (!st.empty() && num > st.top()) {
                nextGreater[st.top()] = num;
                st.pop();
            }

            st.push(num);
        }

        // Build the answer for nums1.
        vector<int> ans;

        for (int num : nums1) {
            if (nextGreater.count(num)) {
                ans.push_back(nextGreater[num]);
            }
            else {
                ans.push_back(-1);
            }
        }

        return ans;
    }
};
