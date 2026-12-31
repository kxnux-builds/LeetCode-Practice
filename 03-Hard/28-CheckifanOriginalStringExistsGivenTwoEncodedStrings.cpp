/*
Problem: Check if an Original String Exists Given Two Encoded Strings
Link: https://leetcode.com/problems/check-if-an-original-string-exists-given-two-encoded-strings/description/
Difficulty: Hard
Topic: String, Dynamic Programming, DFS, Memoization

Problem Statement:
We are given two encoded strings s1 and s2.

An encoded string can contain:
1. Lowercase English letters.
2. Numbers representing the length of replaced substrings.

A number can represent any sequence of lowercase letters
of that length.

Return true if both encoded strings can represent the
same original string. Otherwise, return false.

Example 1:
Input:
s1 = "internationalization"
s2 = "i18n"

Output: true

Explanation:
Both strings can represent "internationalization".

Example 2:
Input:
s1 = "l123e"
s2 = "44"

Output: true

Explanation:
Both strings can represent "leetcode".

Example 3:
Input:
s1 = "a5b"
s2 = "c5b"

Output: false

Explanation:
The first characters are different, and neither encoding
can replace those letters with matching characters.

Approach (DFS + Memoization):

We maintain three variables:

1. i:
   Current position in s1.

2. j:
   Current position in s2.

3. diff:
   Difference between the number of decoded characters
   contributed by s1 and s2.

   diff > 0: s1 is ahead.
   diff < 0: s2 is ahead.
   diff = 0: Both are aligned.

At every recursive state, consider these possibilities:

1. If s1 contains digits:
   Convert consecutive digits into numbers.
   Each possible number increases diff.

   Example:
   "123" can represent:
   1, 12, 123, 2, 23, 3
   depending on how the digits are grouped.

2. If s2 contains digits:
   Convert consecutive digits into numbers.
   Each possible number decreases diff.

3. If diff > 0:
   s1 has extra decoded characters.
   Consume one literal character from s2.

4. If diff < 0:
   s2 has extra decoded characters.
   Consume one literal character from s1.

5. If diff == 0:
   Both current characters must be equal letters.
   Move both pointers forward.

6. If both strings are completely processed and diff == 0:
   Return true.

Memoization:
Store unsuccessful states (i, j, diff) so that the
same state is not calculated repeatedly.

Time Complexity: O(n * m * D)
Space Complexity: O(n * m * D)

Where:
n = length of s1
m = length of s2
D = number of possible decoded-length differences.

Memoization prevents repeated exploration of the same state.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    string a, b;
    int n, m;

    unordered_set<long long> visited;

    bool dfs(int i, int j, int diff) {

        // Both strings are completely processed.
        if (i == n && j == m) {
            return diff == 0;
        }

        // Encode the current state into a unique key.
        long long key =
            (1LL * i * 41 + j) * 40001LL + (diff + 20000);

        // Already explored this unsuccessful state.
        if (visited.count(key)) {
            return false;
        }

        // Case 1: Process digits in s1.
        if (i < n && isdigit(a[i])) {

            int num = 0;

            for (int k = i; k < n && k < i + 3; k++) {

                if (!isdigit(a[k])) {
                    break;
                }

                num = num * 10 + (a[k] - '0');

                if (dfs(k + 1, j, diff + num)) {
                    return true;
                }
            }
        }

        // Case 2: Process digits in s2.
        if (j < m && isdigit(b[j])) {

            int num = 0;

            for (int k = j; k < m && k < j + 3; k++) {

                if (!isdigit(b[k])) {
                    break;
                }

                num = num * 10 + (b[k] - '0');

                if (dfs(i, k + 1, diff - num)) {
                    return true;
                }
            }
        }

        // Case 3: s1 is ahead.
        // Consume one literal character from s2.
        if (diff > 0 && j < m && isalpha(b[j])) {

            if (dfs(i, j + 1, diff - 1)) {
                return true;
            }
        }

        // Case 4: s2 is ahead.
        // Consume one literal character from s1.
        else if (diff < 0 && i < n && isalpha(a[i])) {

            if (dfs(i + 1, j, diff + 1)) {
                return true;
            }
        }

        // Case 5: Both are aligned.
        // Their current literal characters must match.
        else if (diff == 0 &&
                 i < n && j < m &&
                 isalpha(a[i]) && isalpha(b[j]) &&
                 a[i] == b[j]) {

            if (dfs(i + 1, j + 1, 0)) {
                return true;
            }
        }

        // Remember this unsuccessful state.
        visited.insert(key);

        return false;
    }

public:
    bool possiblyEquals(string s1, string s2) {

        a = s1;
        b = s2;

        n = a.size();
        m = b.size();

        visited.clear();

        return dfs(0, 0, 0);
    }
};