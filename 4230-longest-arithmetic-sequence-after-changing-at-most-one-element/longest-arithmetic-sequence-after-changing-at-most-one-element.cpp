
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        int m = n - 1;

        vector<long long> diff(m);

        for (int i = 0; i < m; i++) {
            diff[i] = (long long)nums[i + 1] - nums[i];
        }

        // left[i] = consecutive equal differences ending at i
        // right[i] = consecutive equal differences starting at i

        vector<int> left(m, 1), right(m, 1);

        for (int i = 1; i < m; i++) {
            if (diff[i] == diff[i - 1])
                left[i] = left[i - 1] + 1;
        }

        for (int i = m - 2; i >= 0; i--) {
            if (diff[i] == diff[i + 1])
                right[i] = right[i + 1] + 1;
        }

        int ans = 2;

        // Case 1: Change first or last element
        for (int i = 0; i < m; ) {
            int j = i;

            while (j + 1 < m && diff[j] == diff[j + 1]) {
                j++;
            }

            int len = j - i + 1;

            ans = max(ans, len + 1 + (len < m ? 1 : 0));

            i = j + 1;
        }

        // Case 2: Change a middle element
        for (int k = 1; k < n - 1; k++) {

            long long sum = (long long)nums[k + 1] - nums[k - 1];

            // Required difference must be an integer
            if (sum % 2 != 0) continue;

            long long d = sum / 2;

            int L = 0, R = 0;

            // Equal differences on the left
            if (k >= 2 && diff[k - 2] == d) {
                L = left[k - 2];
            }

            // Equal differences on the right
            if (k + 1 < m && diff[k + 1] == d) {
                R = right[k + 1];
            }

            ans = max(ans, L + R + 3);
        }

        return ans;
    }
};
