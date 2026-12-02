// 1202. Smallest String With Swaps

// You are given a string s, and an array of pairs of indices in the string pairs where pairs[i] = [a, b] indicates 2 indices(0-indexed) of the string.

// You can swap the characters at any pair of indices in the given pairs any number of times.

// Return the lexicographically smallest string that s can be changed to after using the swaps.

// Example 1:

// Input: s = "dcab", pairs = [[0,3],[1,2]]
// Output: "bacd"
// Explaination:
// Swap s[0] and s[3], s = "bcad"
// Swap s[1] and s[2], s = "bacd"
// Example 2:

// Input: s = "dcab", pairs = [[0,3],[1,2],[0,2]]
// Output: "abcd"
// Explaination:
// Swap s[0] and s[3], s = "bcad"
// Swap s[0] and s[2], s = "acbd"
// Swap s[1] and s[2], s = "abcd"
// Example 3:

// Input: s = "cba", pairs = [[0,1],[1,2]]
// Output: "abc"
// Explaination:
// Swap s[0] and s[1], s = "bca"
// Swap s[1] and s[2], s = "bac"
// Swap s[0] and s[1], s = "abc"

// Constraints:

// 1 <= s.length <= 10^5
// 0 <= pairs.length <= 10^5
// 0 <= pairs[i][0], pairs[i][1] < s.length
// s only contains lower case English letters.

class Solution
{
public:
    string smallestStringWithSwaps(string s, vector<vector<int>> &pairs)
    {
        int n = s.size();
        vector<int> parent(n), rank(n, 0);

        // Initialize DSU
        for (int i = 0; i < n; i++)
        {
            parent[i] = i;
        }

        // Find with path compression
        function<int(int)> find = [&](int x)
        {
            if (parent[x] != x)
            {
                parent[x] = find(parent[x]);
            }
            return parent[x];
        };

        // Union by rank
        auto unite = [&](int a, int b)
        {
            int rootA = find(a);
            int rootB = find(b);

            if (rootA == rootB)
                return;

            if (rank[rootA] < rank[rootB])
            {
                parent[rootA] = rootB;
            }
            else if (rank[rootA] > rank[rootB])
            {
                parent[rootB] = rootA;
            }
            else
            {
                parent[rootB] = rootA;
                rank[rootA]++;
            }
        };

        // Connect indices that can be swapped
        for (auto &p : pairs)
        {
            unite(p[0], p[1]);
        }

        // Group indices by connected component
        unordered_map<int, vector<int>> groups;

        for (int i = 0; i < n; i++)
        {
            groups[find(i)].push_back(i);
        }

        // Sort characters in each component
        for (auto &[root, indices] : groups)
        {
            string chars;

            for (int idx : indices)
            {
                chars += s[idx];
            }

            sort(chars.begin(), chars.end());
            sort(indices.begin(), indices.end());

            // Assign smallest characters to smallest indices
            for (int i = 0; i < indices.size(); i++)
            {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};
// TC-->O(NlogN)