class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        string ans="";
        unordered_map<string,int>mp;
        for(int i=0;i<arr.size();i++){
            mp[arr[i]]++;
        }
        for(string n:arr){
            if(mp[n]==1)k--;
            if(k==0){
                ans=n;
                break;
            }
        }
        return ans;
    }
};