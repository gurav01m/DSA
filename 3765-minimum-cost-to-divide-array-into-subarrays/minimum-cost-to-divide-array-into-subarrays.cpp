class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        
        // Prefix sums for nums and cost
        vector<long long> prefNums(n + 1, 0);
        vector<long long> prefCost(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            prefNums[i + 1] = prefNums[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }
        
        // Suffix sum for cost to handle the k * i multiplier shift
        vector<long long> suffCost(n + 1, 0);
        for (int i = n - 1; i >= 0; --i) {
            suffCost[i] = suffCost[i + 1] + cost[i];
        }
        
        // dp[i] = min cost to partition prefix of length i
        vector<long long> dp(n + 1, LLONG_MAX);
        dp[0] = 0;
        
        for (int r = 0; r < n; ++r) {
            for (int l = 0; l <= r; ++l) {
                if (dp[l] == LLONG_MAX) continue;
                
                long long subarrayCost = prefNums[r + 1] * (prefCost[r + 1] - prefCost[l]);
                long long kShiftPenalty = (long long)k * suffCost[l];
                
                dp[r + 1] = min(dp[r + 1], dp[l] + subarrayCost + kShiftPenalty);
            }
        }
        
        return dp[n];
    }
};
