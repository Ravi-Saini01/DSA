// 3983. Subsequence After One Replacement

// You are given two strings s and t consisting of lowercase English letters.

// You may choose at most one index in s and replace the character at that index with any lowercase English letter.

// Return true if it is possible to make s a subsequence of t; otherwise, return false.

// Example 1:

// Input: s = "cat", t = "chat"

// Output: true

// Explanation:

// Replace s[1] from 'a' to 'h'. The resulting string is "cht".
// "cht" is a subsequence of "chat" because we can match 'c', 'h', and 't' in order.
// Example 2:

// Input: s = "plane", t = "apple"

// Output: false

// Explanation:

// The characters 'p', 'l', and 'e' can be matched in t, but the remaining characters cannot be matched while preserving the required order.
// Even after replacing any one character in s, it is impossible to make s a subsequence of t.

// Constraints:

// 1 <= s.length, t.length <= 10^5
// s and t consist only of lowercase English letters.

class Solution
{
public:
    bool canMakeSubsequence(string s, string t)
    {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());

        // pref[i] = smallest ending index in t for s[0..i-1], or m if
        // impossible
        vector<int> pref(n + 1, m);
        pref[0] = -1;
        int j = 0;
        for (int i = 0; i < n && j < m; ++i)
        {
            while (j < m && t[j] != s[i])
            {
                ++j;
            }
            if (j < m)
            {
                pref[i + 1] = j;
                ++j;
            }
            else
            {
                break;
            }
        }

        // Already a subsequence with zero changes
        if (pref[n] < m)
        {
            return true;
        }

        // suff[i] = largest starting index in t for s[i..n-1], or -1 if
        // impossible
        vector<int> suff(n + 1, -1);
        suff[n] = m;
        int k = m - 1;
        for (int i = n - 1; i >= 0 && k >= 0; --i)
        {
            while (k >= 0 && t[k] != s[i])
            {
                --k;
            }
            if (k >= 0)
            {
                suff[i] = k;
                --k;
            }
            else
            {
                break;
            }
        }

        // Try replacing character at index i (0 <= i < n)
        for (int i = 0; i < n; ++i)
        {
            if (pref[i] + 1 < suff[i + 1])
            {
                return true;
            }
        }

        return false;
    }
};
// TC-->O(n+m) where n is the length of s and m is the length of t