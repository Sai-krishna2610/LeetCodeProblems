class Solution {
public:
    int memo[1 << 22];
    int solve(int mask, int n, vector<int>&inDegree, unordered_map<int,vector<int>>&adj, vector<int>&score)
    {
        if(mask == (1<<n)-1)
        {
            return 0;
        }

        if(memo[mask] != -1)
        {
            return memo[mask];
        }
        int pos = __builtin_popcount(mask) + 1;
        int best = 0;
        for(int i=0; i<n;i++)
        {
            if(mask & (1 << i))
            {
                continue;
            }

            if(inDegree[i] != 0)
            {
                continue;
            }

            for(int &child :adj[i])
            {
                inDegree[child]--;
            }
            best = max(best,score[i]*pos + solve(mask|(1<<i), n, inDegree, adj, score ));
            for(int &child :adj[i])
            {
                inDegree[child]++;
            }
        }
        return memo[mask]=best;
    }
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int>inDegree(n,0);
        unordered_map<int,vector<int>>adj;
        for(auto &edge: edges)
        {
            int u = edge[0];
            int v = edge[1];

            adj[u].push_back(v);
            inDegree[v]++;

        }
        memset(memo, -1, sizeof(memo));
        return solve(0,n, inDegree, adj, score);
    }
};