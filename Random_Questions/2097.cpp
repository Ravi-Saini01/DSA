// 2097. Valid Arrangement of Pairs

// You are given a 0-indexed 2D integer array pairs where pairs[i] = [starti, endi]. An arrangement of pairs is valid if for every index i where 1 <= i < pairs.length, we have endi-1 == starti.

// Return any valid arrangement of pairs.

// Note: The inputs will be generated such that there exists a valid arrangement of pairs.

// Example 1:

// Input: pairs = [[5,1],[4,5],[11,9],[9,4]]
// Output: [[11,9],[9,4],[4,5],[5,1]]
// Explanation:
// This is a valid arrangement since endi-1 always equals starti.
// end0 = 9 == 9 = start1
// end1 = 4 == 4 = start2
// end2 = 5 == 5 = start3
// Example 2:

// Input: pairs = [[1,3],[3,2],[2,1]]
// Output: [[1,3],[3,2],[2,1]]
// Explanation:
// This is a valid arrangement since endi-1 always equals starti.
// end0 = 3 == 3 = start1
// end1 = 2 == 2 = start2
// The arrangements [[2,1],[1,3],[3,2]] and [[3,2],[2,1],[1,3]] are also valid.
// Example 3:

// Input: pairs = [[1,2],[1,3],[2,1]]
// Output: [[1,2],[2,1],[1,3]]
// Explanation:
// This is a valid arrangement since endi-1 always equals starti.
// end0 = 2 == 2 = start1
// end1 = 1 == 1 = start2

// Constraints:

// 1 <= pairs.length <= 10^5
// pairs[i].length == 2
// 0 <= starti, endi <= 10^9
// starti != endi
// No two pairs are exactly the same.
// There exists a valid arrangement of pairs.

class Solution
{
public:
    vector<vector<int>> validArrangement(vector<vector<int>> &pairs)
    {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> outDeg, inDeg;

        adj.reserve(pairs.size() * 2);
        outDeg.reserve(pairs.size() * 2);
        inDeg.reserve(pairs.size() * 2);

        for (const auto &p : pairs)
        {
            int u = p[0], v = p[1];
            adj[u].push_back(v);
            outDeg[u]++;
            inDeg[v]++;
        }

        // Start at the node with outDeg - inDeg == 1 (open Eulerian trail),
        // or any starting node if all degrees match (closed Eulerian cycle).
        int start = pairs[0][0];
        for (const auto &[u, deg] : outDeg)
        {
            if (deg - inDeg[u] == 1)
            {
                start = u;
                break;
            }
        }

        // Iterative Hierholzer's algorithm to avoid recursion depth issues on N
        // = 10^5
        vector<int> stk;
        stk.reserve(pairs.size() + 1);
        stk.push_back(start);

        vector<int> path;
        path.reserve(pairs.size() + 1);

        while (!stk.empty())
        {
            int curr = stk.back();
            auto &neighbors = adj[curr];
            if (!neighbors.empty())
            {
                int nxt = neighbors.back();
                neighbors.pop_back();
                stk.push_back(nxt);
            }
            else
            {
                path.push_back(curr);
                stk.pop_back();
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> ans;
        ans.reserve(pairs.size());
        for (size_t i = 0; i + 1 < path.size(); ++i)
        {
            ans.push_back({path[i], path[i + 1]});
        }

        return ans;
    }
};
// TC-->O(N)