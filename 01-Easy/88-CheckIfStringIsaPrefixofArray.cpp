/*
Problem: Check If String Is a Prefix of Array
Link: https://leetcode.com/problems/check-if-string-is-a-prefix-of-array/description/
Difficulty: Easy
Topic: String / Array / Two Pointers

Problem Statement:
You are given a string s and an array of strings words.

Determine whether s can be formed by concatenating the
first k strings of words in their original order.

Here, k must be positive and cannot exceed words.size().

Return true if s can be formed this way.
Otherwise, return false.

Example 1:
Input: s = "iloveleetcode",
       words = ["i","love","leetcode","apples"]
Output: true

Explanation:
"i" + "love" + "leetcode" = "iloveleetcode"

Example 2:
Input: s = "iloveleetcode",
       words = ["apples","i","love","leetcode"]
Output: false

Explanation:
The first word is "apples", which does not match
the beginning of s.

Approach (Two Pointers):
1. Initialize an index i = 0 to track the current
   position in string s.
2. Traverse each word in the words array.
3. Compare every character of the current word with s[i].
4. If a character does not match, return false.
5. Increment i whenever a character matches.
6. After completing each word, check whether i == s.size().
7. If yes, return true because s is formed using
   complete words from the beginning.
8. If all words are exhausted without matching s completely,
   return false.

Time Complexity: O(min(n, total characters in words))
Space Complexity: O(1)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int i = 0;
        int n = s.size();

        for (string& word : words) {

            for (char ch : word) {

                // Check bounds and character matching.
                if (i >= n || s[i] != ch) {
                    return false;
                }

                i++;
            }

            // s must end exactly at a word boundary.
            if (i == n) {
                return true;
            }
        }

        return false;
    }
};