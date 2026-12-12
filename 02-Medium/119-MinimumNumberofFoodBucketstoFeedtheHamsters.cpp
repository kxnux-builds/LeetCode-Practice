/*
Problem: Minimum Number of Food Buckets to Feed the Hamsters
Link: https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/
Difficulty: Medium
Topic: String / Greedy

Problem Statement:
You are given a string hamsters.

'H' represents a hamster.
'.' represents an empty position.

You can place a food bucket at any empty position.
A hamster can be fed if there is a bucket immediately
to its left or right.

Return the minimum number of buckets required to feed
all hamsters. Return -1 if it is impossible.

Example 1:
Input: hamsters = "H..H"
Output: 2

Example 2:
Input: hamsters = ".H.H."
Output: 1

Example 3:
Input: hamsters = ".HHH."
Output: -1

Explanation:
For ".H.H.", placing one bucket between the two hamsters
feeds both of them.

Approach (Greedy):
1. Traverse the string from left to right.
2. If the current position is '.', skip it.
3. If the current hamster is already fed by a bucket
   on its left, skip it.
4. Otherwise, prefer placing a bucket on its right
   because it may also feed the next hamster.
5. If the right position is unavailable, place a bucket
   on the left if that position is empty.
6. If neither position is available, return -1.
7. Return the total number of buckets.

Time Complexity: O(n)
Space Complexity: O(1)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        int buckets = 0;

        for (int i = 0; i < n; i++) {
            if (hamsters[i] != 'H') {
                continue;
            }

            // Already fed by a bucket placed on the left.
            if (i > 0 && hamsters[i - 1] == 'B') {
                continue;
            }

            // Prefer placing a bucket on the right.
            if (i + 1 < n && hamsters[i + 1] == '.') {
                hamsters[i + 1] = 'B';
                buckets++;
            }

            // Otherwise, try placing it on the left.
            else if (i > 0 && hamsters[i - 1] == '.') {
                hamsters[i - 1] = 'B';
                buckets++;
            }

            // No available adjacent empty position.
            else {
                return -1;
            }
        }

        return buckets;
    }
};