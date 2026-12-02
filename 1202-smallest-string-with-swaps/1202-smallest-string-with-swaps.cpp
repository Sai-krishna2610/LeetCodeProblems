
class Solution {
public:
    vector<int> parent, size;

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    void unite(int u, int v) {
        u = find(u);
        v = find(v);

        if (u == v) return;

        if (size[u] < size[v])
            swap(u, v);

        parent[v] = u;
        size[u] += size[v];
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        parent.resize(n);
        size.assign(n, 1);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        for (auto &p : pairs) {
            unite(p[0], p[1]);
        }

        unordered_map<int, vector<int>> mp;

        for (int i = 0; i < n; i++) {
            int root = find(i);
            mp[root].push_back(i);
        }

        for (auto &it : mp) {
            vector<int>& indices = it.second;
            string chars = "";

            for (int idx : indices)
                chars += s[idx];

            sort(chars.begin(), chars.end());
            sort(indices.begin(), indices.end());

            for (int i = 0; i < indices.size(); i++) {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};
