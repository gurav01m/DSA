#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        long long totalRange = 0;

        for (int i = 0; i < n; ++i) {
            int minVal = nums[i];
            int maxVal = nums[i];
            for (int j = i; j < n; ++j) {
                minVal = min(minVal, nums[j]);
                maxVal = max(maxVal, nums[j]);
                totalRange += static_cast<long long>(maxVal) - minVal;
            }
        }

        return totalRange;
    }
};
