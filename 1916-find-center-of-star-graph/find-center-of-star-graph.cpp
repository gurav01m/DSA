class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        unordered_map<int,int>mp;
        for(vector<int> n:edges){
            for(int k:n){
                mp[k]++;
            }
        }
        int ans=0;
        int curr=0;
        for(auto it:mp){
            if(it.second>curr){
                curr=it.second;
                ans=it.first;
            }
        }

        return ans;
    }
};