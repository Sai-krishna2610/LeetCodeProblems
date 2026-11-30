class Solution {
public:
    vector<int> par, sz;

    int findParent(int node) {
        if (par[node] == node)
            return node;

        return par[node] = findParent(par[node]);
    }

    void mergeGroups(int a, int b) {
        a = findParent(a);
        b = findParent(b);

        if (a == b)
            return;

        if (sz[a] < sz[b]) {
            par[a] = b;
        }
        else if (sz[a] > sz[b]) {
            par[b] = a;
        }
        else {
            par[b] = a;
            sz[a]++;
        }
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {

        par.resize(n);
        sz.assign(n, 0);

        for (int i = 0; i < n; i++) {
            par[i] = i;
        }

        vector<bool> ans;

        for (const auto& req : requests) {
            int a = findParent(req[0]);
            int b = findParent(req[1]);

            bool valid = true;

            if (a != b) {
                for (const auto& edge : restrictions) {
                    int x = findParent(edge[0]);
                    int y = findParent(edge[1]);

                    if ((x == a && y == b) || (x == b && y == a)) {
                        valid = false;
                        break;
                    }
                }
            }

            ans.push_back(valid);

            if (valid) {
                mergeGroups(a, b);
            }
        }

        return ans;
    }
};