class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<bool>list(101,false);
        int n=bulbs.size();
        for(int i=0;i<n;i++){
            list[bulbs[i]]=!list[bulbs[i]];
        }
        vector<int>ans;
        for(int i=1;i<=100;i++){
            if(list[i]==true){
                ans.push_back(i);
            }
        }
        return ans;
    }
};