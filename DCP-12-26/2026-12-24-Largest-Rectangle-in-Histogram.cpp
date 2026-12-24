// Problem: A bar chart is given as a list of non-negative heights, where every
// bar is 1 unit wide and the bars stand side by side. Find the area of the
// biggest axis-aligned rectangle that fits completely inside the bars.
//
// Example 1: heights = [4, 1, 3, 5, 3, 1]  ->  9   (height 3 over [3,5,3])
// Example 2: heights = [2, 0, 2]           ->  2   (the 0 splits the chart)
//
// Approach: monotonic stack. Keep indices of bars with increasing heights. When
// a lower bar arrives, every taller bar on the stack can no longer extend to
// the right, so pop it and settle its best rectangle: its right limit is the
// current index and its left limit is the new stack top. A virtual bar of
// height 0 at the end flushes whatever is left.
// Time: O(n) (each index is pushed and popped once), Space: O(n)
class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        int n = heights.size();
        vector<int> st; // indices, heights strictly increasing
        int best = 0;

        for (int i = 0; i <= n; i++) {
            int cur = (i == n) ? 0 : heights[i];
            while (!st.empty() && heights[st.back()] >= cur) {
                int h = heights[st.back()];
                st.pop_back();
                int left = st.empty() ? -1 : st.back();
                best = max(best, h * (i - left - 1));
            }
            st.push_back(i);
        }
        return best;
    }
};
