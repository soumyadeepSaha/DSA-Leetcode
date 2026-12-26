// Problem: A crate is modelled as a grid where 0 is an empty slot, 1 is a fresh
// orange and 2 is a rotten one. Each minute, every fresh orange that touches a
// rotten one (up, down, left or right) turns rotten too. Find how many minutes
// pass until no fresh orange is left, or return -1 if some can never rot.
//
// Example 1: grid = [[2, 1, 0], [1, 1, 1], [0, 1, 2]]  ->  2
//            (the centre orange is the last one, two steps from either corner)
// Example 2: grid = [[2, 0, 1]]                        -> -1
//            (the empty slot shields the last orange)
//
// Approach: multi-source BFS. All rotten oranges spread at the same time, so
// put every one of them in the queue at minute 0 and expand level by level;
// each level is one minute. The first time BFS reaches an orange is the
// earliest minute it can rot. Count fresh oranges up front: stop when the count
// hits 0, and if the queue dries up before that, the rest are unreachable.
// Time: O(m * n) (each cell enters the queue at most once), Space: O(m * n)
//
// Note: the grid is updated in place, which doubles as the visited marker.
class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        queue<pair<int, int>> q;
        int fresh = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 2) q.push({i, j});
                else if (grid[i][j] == 1) fresh++;
            }
        }

        const int dir[5] = {0, 1, 0, -1, 0};
        int minutes = 0;

        while (fresh > 0 && !q.empty()) {
            minutes++;
            for (int size = q.size(); size > 0; size--) {
                auto [x, y] = q.front();
                q.pop();
                for (int d = 0; d < 4; d++) {
                    int nx = x + dir[d], ny = y + dir[d + 1];
                    if (nx < 0 || ny < 0 || nx >= m || ny >= n) continue;
                    if (grid[nx][ny] != 1) continue;
                    grid[nx][ny] = 2;
                    fresh--;
                    q.push({nx, ny});
                }
            }
        }
        return fresh == 0 ? minutes : -1;
    }
};
