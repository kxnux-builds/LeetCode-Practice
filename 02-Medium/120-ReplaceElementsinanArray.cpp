/*
Problem: Replace Elements in an Array
Link: https://leetcode.com/problems/replace-elements-in-an-array/description/
Difficulty: Medium
Topic: Array / Hash Table / Simulation

Problem Statement:
You are given an array nums containing distinct positive integers
and a 2D array operations.

For each operation [x, y], replace the number x in nums with y.

It is guaranteed that:
- x exists in nums.
- y does not exist in nums at that moment.

Return the final modified array.

Example 1:
Input: nums = [1,2,4,6],
       operations = [[1,3],[4,7],[6,1]]
Output: [3,2,7,1]

Example 2:
Input: nums = [1,2],
       operations = [[1,3],[2,1],[3,2]]
Output: [2,1]

Explanation:
Instead of searching the array for every operation,
store the index of each number using a hash map.

For every operation [x, y]:
- Find the index of x.
- Replace nums[index] with y.
- Update the index of y in the map.

Approach (Hash Map):
1. Create an unordered_map to store each number and its index.
2. Traverse nums and store mp[nums[i]] = i.
3. Traverse all operations.
4. For each operation [x, y]:
   - Find the index of x using mp[x].
   - Replace nums[index] with y.
   - Update mp[y] = index.
5. Return the modified nums array.

Time Complexity: O(n + m) average
Space Complexity: O(n)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> mp;

        for (int i = 0; i < nums.size(); i++) {
            mp[nums[i]] = i;
        }

        for (auto& op : operations) {
            int oldValue = op[0];
            int newValue = op[1];

            int index = mp[oldValue];

            nums[index] = newValue;

            mp.erase(oldValue);
            mp[newValue] = index;
        }

        return nums;
    }
};