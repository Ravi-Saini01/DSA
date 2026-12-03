// 1203. Sort Items by Groups Respecting Dependencies

// There are n items each belonging to zero or one of m groups where group[i] is the group that the i-th item belongs to and it's equal to -1 if the i-th item belongs to no group. The items and the groups are zero indexed. A group can have no item belonging to it.

// Return a sorted list of the items such that:

// The items that belong to the same group are next to each other in the sorted list.
// There are some relations between these items where beforeItems[i] is a list containing all the items that should come before the i-th item in the sorted array (to the left of the i-th item).
// Return any solution if there is more than one solution and return an empty list if there is no solution.

// Example 1:

// Input: n = 8, m = 2, group = [-1,-1,1,0,0,1,0,-1], beforeItems = [[],[6],[5],[6],[3,6],[],[],[]]
// Output: [6,3,4,1,5,2,0,7]
// Example 2:

// Input: n = 8, m = 2, group = [-1,-1,1,0,0,1,0,-1], beforeItems = [[],[6],[5],[6],[3],[],[4],[]]
// Output: []
// Explanation: This is the same as example 1 except that 4 needs to be before 6 in the sorted list.

// Constraints:

// 1 <= m <= n <= 3 * 10^4
// group.length == beforeItems.length == n
// -1 <= group[i] <= m - 1
// 0 <= beforeItems[i].length <= n - 1
// 0 <= beforeItems[i][j] <= n - 1
// i != beforeItems[i][j]
// beforeItems[i] does not contain duplicates elements.

class Solution
{
public:
    vector<int> topologicalSort(const vector<vector<int>> &adj,
                                vector<int> &indegree, int count)
    {
        queue<int> q;
        for (int i = 0; i < count; ++i)
        {
            if (indegree[i] == 0)
            {
                q.push(i);
            }
        }

        vector<int> result;
        result.reserve(count);

        while (!q.empty())
        {
            int curr = q.front();
            q.pop();
            result.push_back(curr);

            for (int next : adj[curr])
            {
                if (--indegree[next] == 0)
                {
                    q.push(next);
                }
            }
        }

        return result.size() == count ? result : vector<int>{};
    }
    vector<int> sortItems(int n, int m, vector<int> &group,
                          vector<vector<int>> &beforeItems)
    {
        // 1. Assign unique group IDs to ungrouped items (-1)
        int groupId = m;
        for (int i = 0; i < n; ++i)
        {
            if (group[i] == -1)
            {
                group[i] = groupId++;
            }
        }

        // 2. Build graphs for items and groups
        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupAdj(groupId);
        vector<int> groupIndegree(groupId, 0);

        for (int curr = 0; curr < n; ++curr)
        {
            for (int prev : beforeItems[curr])
            {
                // Item dependency
                itemAdj[prev].push_back(curr);
                itemIndegree[curr]++;

                // Group dependency (only if they belong to different groups)
                if (group[prev] != group[curr])
                {
                    groupAdj[group[prev]].push_back(group[curr]);
                    groupIndegree[group[curr]]++;
                }
            }
        }

        // 3. Topologically sort both groups and items
        vector<int> sortedGroups =
            topologicalSort(groupAdj, groupIndegree, groupId);
        if (sortedGroups.empty())
            return {};

        vector<int> sortedItems = topologicalSort(itemAdj, itemIndegree, n);
        if (sortedItems.empty())
            return {};

        // 4. Bucket sorted items into their respective groups
        vector<vector<int>> itemsInGroup(groupId);
        for (int item : sortedItems)
        {
            itemsInGroup[group[item]].push_back(item);
        }

        // 5. Assemble final answer following the sorted group order
        vector<int> answer;
        answer.reserve(n);
        for (int grp : sortedGroups)
        {
            for (int item : itemsInGroup[grp])
            {
                answer.push_back(item);
            }
        }

        return answer;
    }
};
// TC-->O(N+E)