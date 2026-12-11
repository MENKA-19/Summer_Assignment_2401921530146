class Solution {
public:
 vector<int> parent;

    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]);
    }

    void unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) parent[root_i] = root_j;
    }

    int swimInWater(vector<vector<int>>& grid) {
        int n = grid.size();
        parent.resize(n * n);
        iota(parent.begin(), parent.end(), 0);

        // Store {elevation, row, col}
        vector<array<int, 3>> cells;
        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < n; ++c) {
                cells.push_back({grid[r][c], r, c});
            }
        }
        sort(cells.begin(), cells.end());

        vector<vector<bool>> active(n, vector<bool>(n, false));
        int dirs[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

        for (auto& [t, r, c] : cells) {
            active[r][c] = true;
            for (auto& d : dirs) {
                int nr = r + d[0], nc = c + d[1];
                if (nr >= 0 && nr < n && nc >= 0 && nc < n && active[nr][nc]) {
                    unite(r * n + c, nr * n + nc);
                }
            }
            if (find(0) == find(n * n - 1)) return t;
        }
        return -1;        
    }
};