class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n=nums.size();
        int ans=INT_MAX;
        int ansIndex=0;
        vector<long long>sufArray(n,0);
        vector<long long>pre(n,nums[0]);
        for(int i=n-2;i>=0;i--)
        {
            sufArray[i]=nums[i+1]+sufArray[i+1];
        }
        for(int i=n-2;i>=0;i--)
        {
            sufArray[i]=sufArray[i]/((n-1)-(i));
        }
        for(int i=0;i<n;i++)
        {
            if(i>0)
            pre[i]=nums[i]+pre[i-1];

            if(ans>abs(pre[i]/(i+1)-sufArray[i]))
            {
                ans=abs(pre[i]/(i+1)-sufArray[i]);
                ansIndex=i;
            }
            
        }
        return ansIndex;
    }
};