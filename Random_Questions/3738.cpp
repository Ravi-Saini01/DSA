// 3738. Longest Non-Decreasing Subarray After Replacing at Most One Element

// You are given an integer array nums.

// You are allowed to replace at most one element in the array with any other integer value of your choice.

// Return the length of the longest non-decreasing subarray that can be obtained after performing at most one replacement.

// An array is said to be non-decreasing if each element is greater than or equal to its previous one (if it exists).

// Example 1:

// Input: nums = [1,2,3,1,2]

// Output: 4

// Explanation:

// Replacing nums[3] = 1 with 3 gives the array [1, 2, 3, 3, 2].

// The longest non-decreasing subarray is [1, 2, 3, 3], which has a length of 4.

// Example 2:

// Input: nums = [2,2,2,2,2]

// Output: 5

// Explanation:

// All elements in nums are equal, so it is already non-decreasing and the entire nums forms a subarray of length 5.

// Constraints:

// 1 <= nums.length <= 10^5
// -109 <= nums[i] <= 10^9​​​​​​​

class Solution
{
public:
    int longestSubarray(vector<int> &nums)
    {
        int n = nums.size();

        int prevSubarrayLen = 0;
        int i = 0;

        int result = 1;

        while (i < n)
        {
            int j = i;
            while (j + 1 < n && nums[j] <= nums[j + 1])
                j++;

            int len = j - i + 1;

            // case-1 Increase by +1
            result = max(result, min(len + 1, n));

            // Case 2 : explore merging
            if (i >= 2)
            {
                bool changeLeft = (nums[i - 2] <= nums[i]);

                bool changeCurr = (i + 1 < n) && (nums[i - 1] <= nums[i + 1]);

                if (changeLeft || changeCurr)
                {
                    result = max(result, prevSubarrayLen + len);
                }
            }

            prevSubarrayLen = len;
            i = j + 1;
        }

        return result;
    }
};
// TC-->O(N)