class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n=nums.size();
        long long total=0,preSum=0;
        long long ans=LLONG_MAX;
        int ansIndex=0;

        for(int num:nums)
        {
            total+=num;
        }
        for(int i=0;i<n;i++)
        {
            preSum+=nums[i];
            long long leftAvg=preSum/(i+1);
            long long rightSum=total-preSum;

            long long rightAvg = (i == n-1) ? 0 : rightSum / (n-1-i);

            int diff=abs(leftAvg - rightAvg);
            if(diff<ans)
            {
                ans=diff;
                ansIndex=i;
            }
        }
        return ansIndex;
    }
};