class Solution {
public:
    int candy(vector<int>& ratings) {
        int n=ratings.size();
        int sum=1;
        int i=1;
        while(i<n){
            if(ratings[i]==ratings[i-1]){
                sum++;
                i++;
                continue;
            }
            int peak=1;
            while(i<n && ratings[i]>ratings[i-1]){
                peak++;
                sum+=peak;
                i++;
            }
            int low=1;
            while(i<n && ratings[i]<ratings[i-1]){
                sum+=low;
                low++;
                i++;
            }
            if(low>peak)sum+=low-peak;

        }
        
        return sum;
    }
};