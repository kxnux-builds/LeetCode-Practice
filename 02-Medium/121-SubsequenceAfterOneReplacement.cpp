/*
Problem: Subsequence After One Replacement
Link: https://leetcode.com/problems/subsequence-after-one-replacement/description/
Difficulty: Medium
Topic: String / Two Pointers / Greedy / Prefix-Suffix

Problem Statement:
You are given two strings s and t consisting of lowercase
English letters.

You can choose at most one index in s and replace the character
at that index with any lowercase English letter.

Return true if it is possible to make s a subsequence of t.
Otherwise, return false.

Example 1:
Input: s = "cat", t = "chat"
Output: true

Example 2:
Input: s = "plane", t = "apple"
Output: false

Explanation:
We need to match all characters of s in t in the same order,
allowing at most one character of s to be replaced.

Approach (Prefix and Suffix):
1. Create a prefix array to store the earliest position in t
   where each character of s can be matched from left to right.
2. Create a suffix array to store the latest position in t
   where each character of s can be matched from right to left.
3. If the entire string s is already a subsequence of t,
   return true.
4. Try every index i in s as the replacement position.
5. Let left be the position matching s[i-1] and right be
   the position matching s[i+1].
6. If there is at least one available position between left
   and right, the replacement is possible.
7. Return false if no valid replacement position exists.

Time Complexity: O(m + n)
Space Complexity: O(m)

Where m = s.length() and n = t.length().
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int m = s.size();
        int n = t.size();

        if (m > n) return false;

        vector<int> prefix(m, n);
        vector<int> suffix(m, -1);

        // Find earliest matching positions.
        int j = 0;

        for (int i = 0; i < m; i++) {
            while (j < n && s[i] != t[j]) {
                j++;
            }

            prefix[i] = j;
            j++;
        }

        // Already a subsequence.
        if (prefix[m - 1] < n) {
            return true;
        }

        // Find latest matching positions.
        j = n - 1;

        for (int i = m - 1; i >= 0; i--) {
            while (j >= 0 && s[i] != t[j]) {
                j--;
            }

            suffix[i] = j;
            j--;
        }

        // Try replacing each character of s.
        for (int i = 0; i < m; i++) {
            int left = (i == 0) ? -1 : prefix[i - 1];
            int right = (i == m - 1) ? n : suffix[i + 1];

            if (left + 1 < right) {
                return true;
            }
        }

        return false;
    }
};