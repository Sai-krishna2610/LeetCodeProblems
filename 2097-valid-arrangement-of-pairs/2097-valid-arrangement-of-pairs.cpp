class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int,deque<int>>adjList;
        unordered_map<int,int>in,out;
        for(vector<int>p:pairs)
        {
            int startNode=p[0];
            int endNode=p[1];

            adjList[startNode].push_back(endNode);
            out[startNode]++;
            in[endNode]++;
        }
        int start=-1;

        for(pair<const int,int>key:out)
        {
            int nodeValue=key.first;
            if(out[nodeValue]-in[nodeValue]==1)
            {
                start=nodeValue;
                break;
            }
        }
        if(start==-1)
        {
            start=pairs[0][0];
        }


        vector<int>res;
        stack<int>st;
        st.push(start);
        while(!st.empty())
        {
            int node=st.top();
            if(!adjList[node].empty())
            {
                int next=adjList[node].front();
                st.push(next);
                adjList[node].pop_front();
            }
            else
            {
                res.push_back(node);
                st.pop();
            }
        }
        reverse(res.begin(),res.end());

        vector<vector<int>>ans;
        for(int i=1;i<res.size();i++)
        {
            ans.push_back({res[i-1],res[i]});
        }
        return ans;
    }
};