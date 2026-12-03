class Solution {
public:
    vector<int> topologicalSort(vector<vector<int>>& adj, vector<int>& indegree) {
        queue<int> q;

        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> ans;

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            ans.push_back(node);

            for (int adjNode : adj[node]) {
                indegree[adjNode]--;

                if (indegree[adjNode] == 0) {
                    q.push(adjNode);
                }
            }
        }

        if (ans.size() != adj.size()) {
            return {};
        }

        return ans;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupAdj(m);
        vector<int> groupIndegree(m, 0);

        vector<vector<int>> groupItems(m);

        for (int i = 0; i < n; i++) {
            groupItems[group[i]].push_back(i);
        }

        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {

                itemAdj[prev].push_back(i);
                itemIndegree[i]++;

                if (group[prev] != group[i]) {
                    groupAdj[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        vector<int> groupOrder = topologicalSort(groupAdj, groupIndegree);

        if (groupOrder.empty() && m > 0) {
            return {};
        }

        vector<int> itemOrder = topologicalSort(itemAdj, itemIndegree);

        if (itemOrder.empty() && n > 0) {
            return {};
        }

        vector<vector<int>> sortedItems(m);

        for (int item : itemOrder) {
            sortedItems[group[item]].push_back(item);
        }

        vector<int> ans;

        for (int g : groupOrder) {
            for (int item : sortedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};