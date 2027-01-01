class Solution {
public:
    int f(int ind,vector<int>nums,vector<int>&dp){
        dp[0]=nums[0];
        int negative=0;
        for(int i=1;i<nums.size();i++){
            int take=nums[i]+(i>=2?dp[i-2]:0);
            int nottake=dp[i-1];
            dp[i]=max(take,nottake);
        }
        return dp[nums.size()-1];

    }
    int rob(vector<int>& nums) {
        int n=nums.size();
        vector<int>dp(n,-1);
        return f(n-1,nums,dp);
    }
};