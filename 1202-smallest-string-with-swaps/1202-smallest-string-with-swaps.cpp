class Solution {
    vector<int> parent, sz;

    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]); // Path compression
    }

    void unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            if (sz[root_i] < sz[root_j]) swap(root_i, root_j);
            parent[root_j] = root_i; // Union by size
            sz[root_i] += sz[root_j];
        }
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        parent.resize(n);
        sz.assign(n, 1);
        iota(parent.begin(), parent.end(), 0);

        // 1. Group connected indices
        for (const auto& p : pairs) {
            unite(p[0], p[1]);
        }

        // 2. Map each component root to its list of indices
        unordered_map<int, vector<int>> components;
        for (int i = 0; i < n; ++i) {
            components[find(i)].push_back(i);
        }

        // 3. Sort characters within each component and place them back
        string res = s;
        for (auto& [root, indices] : components) {
            string chars = "";
            for (int idx : indices) {
                chars += s[idx];
            }
            sort(chars.begin(), chars.end());
            
            // 'indices' is already sorted in ascending order since we iterated i = 0 to n-1
            for (int i = 0; i < indices.size(); ++i) {
                res[indices[i]] = chars[i];
            }
        }

        return res;
    }
};