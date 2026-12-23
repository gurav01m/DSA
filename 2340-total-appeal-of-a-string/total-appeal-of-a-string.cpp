class Solution {
public:
    long long appealSum(string s) {
        vector<int>last(26,-1);
        long long result=0;
        for(int i=0;i<s.size();i++){
            int idx=s[i]-'a';
            int lastidx=last[idx];
            result+=1LL*(i-lastidx)*(s.size()-i);
            last[idx]=i;
        }
        return result;
    }
};