// 3934. Smallest Unique Subarray

// You are given an integer array nums.

// Find the minimum length of a subarray that is not identical to any other subarray in nums.

// Return an integer denoting the minimum possible length of such a subarray.

// Two subarrays are considered identical if they have the same length and the same elements in corresponding positions.

// Example 1:

// Input: nums = [3,3,3]

// Output: 3

// Explanation:

// Subarrays of length 1: [3] → appears 3 times
// Subarrays of length 2: [3, 3] → appears 2 times
// Subarrays of length 3: [3, 3, 3] → appears once
// The subarray [3, 3, 3] is unique, so the smallest unique subarray length is 3.

// Example 2:

// Input: nums = [2,1,2,3,3]

// Output: 1

// Explanation:

// Subarrays of length 1:

// [2] → appears 2 times
// [1] → appears once
// [3] → appears 2 times
// The subarray [1] is unique, so the smallest unique subarray length is 1.
// Example 3:

// Input: nums = [1,1,2,2,1]

// Output: 2

// Explanation:

// Subarrays of length 1:

// [1] → appears 3 times
// [2] → appears 2 times
// Subarrays of length 2:

// [1, 1] → appears once
// [1, 2] → appears once
// [2, 2] → appears once
// [2, 1] → appears once
// There is at least one subarray of length 2 that is unique, so the smallest unique subarray length is 2.

// Constraints:

// 1 <= nums.length <= 10^5
// 1 <= nums[i] <= 10^5

class Solution
{
public:
    int smallestUniqueSubarray(vector<int> &nums)
    {
        int n = nums.size();

        // Build suffix array
        vector<int> sa(n), rank(n), temp(n);

        for (int i = 0; i < n; i++)
        {
            sa[i] = i;
            rank[i] = nums[i];
        }

        for (int len = 1; len < n; len *= 2)
        {
            auto cmp = [&](int a, int b)
            {
                if (rank[a] != rank[b])
                    return rank[a] < rank[b];

                int ra = (a + len < n) ? rank[a + len] : -1;
                int rb = (b + len < n) ? rank[b + len] : -1;

                return ra < rb;
            };

            sort(sa.begin(), sa.end(), cmp);

            temp[sa[0]] = 0;

            for (int i = 1; i < n; i++)
            {
                temp[sa[i]] = temp[sa[i - 1]] + cmp(sa[i - 1], sa[i]);
            }

            rank = temp;

            if (rank[sa[n - 1]] == n - 1)
                break;
        }

        // Build LCP array using Kasai's algorithm
        vector<int> lcp(n, 0);

        for (int i = 0; i < n; i++)
        {
            rank[sa[i]] = i;
        }

        int h = 0;

        for (int i = 0; i < n; i++)
        {
            int r = rank[i];

            if (r == 0)
                continue;

            int j = sa[r - 1];

            while (i + h < n && j + h < n && nums[i + h] == nums[j + h])
            {
                h++;
            }

            lcp[r] = h;

            if (h > 0)
                h--;
        }

        // Find the minimum length of a unique subarray
        int ans = n;

        for (int i = 0; i < n; i++)
        {
            int maxLCP = 0;

            if (i > 0)
                maxLCP = max(maxLCP, lcp[i]);

            if (i + 1 < n)
                maxLCP = max(maxLCP, lcp[i + 1]);

            int uniqueLength = maxLCP + 1;

            if (sa[i] + uniqueLength <= n)
            {
                ans = min(ans, uniqueLength);
            }
        }

        return ans;
    }
};
// TC-->O(nlogn) for building suffix array and LCP array