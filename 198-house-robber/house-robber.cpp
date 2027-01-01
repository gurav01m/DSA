class Solution {
public:
    int f(int ind,vector<int>nums){
        int prev=nums[0];
        int prev_prev=0;
        int negative=0;
        for(int i=1;i<nums.size();i++){
            int take=nums[i]+(i>=2?prev_prev:0);
            int nottake=prev;
            prev_prev=prev;
            prev=max(take,nottake);
        }
        return prev;

    }
    int rob(vector<int>& nums) {
        int n=nums.size();
        return f(n-1,nums);
    }
};