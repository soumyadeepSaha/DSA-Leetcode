// https://leetcode.com/problems/minimum-deletions-for-at-most-k-distinct-characters/
// Approach: count letters, sort descending, delete everything past the top k.
// Time: O(n), Space: O(1) (fixed 26-letter array)
class Solution {
public:
    int minDeletion(string s, int k) {
        array<int, 26> freq{};
        for (char c : s) freq[c - 'a']++;

        sort(freq.begin(), freq.end(), greater<int>());

        int deletions = 0;
        for (int i = k; i < 26; i++) deletions += freq[i];
        return deletions;
    }
};
