// Problem: You are given a list of integers (they may be negative or zero) and
// a target k. Count how many contiguous, non-empty blocks of the list add up
// to exactly k. Blocks at different positions count separately.
//
// Example 1: nums = [3, 4, -7, 7], k = 7  ->  3   ([3,4], [7], [3,4,-7,7])
// Example 2: nums = [0, 0], k = 0         ->  3   ([0], [0], [0,0])
//
// Approach: prefix sums + hash map. A block ending at the current index sums to
// k exactly when some earlier prefix equals (current prefix - k). Keep a count
// of every prefix seen so far and add up the matches in one pass. A sliding
// window would not work here because negative values break monotonicity.
// Time: O(n) on average, Space: O(n)
class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        unordered_map<long long, int> seen;
        seen[0] = 1; // empty prefix, for blocks starting at index 0

        long long prefix = 0;
        int count = 0;
        for (int x : nums) {
            prefix += x;
            auto it = seen.find(prefix - k);
            if (it != seen.end()) count += it->second;
            seen[prefix]++;
        }
        return count;
    }
};
