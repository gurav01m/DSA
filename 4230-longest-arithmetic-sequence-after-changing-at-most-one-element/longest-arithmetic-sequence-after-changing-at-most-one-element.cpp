
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> L(n, 2), R(n, 2);

        L[0] = 1;
        R[n - 1] = 1;

        // L[i] = longest arithmetic subarray ending at i
        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] ==
                nums[i - 1] - nums[i - 2]) {
                L[i] = L[i - 1] + 1;
            }
        }

        // R[i] = longest arithmetic subarray starting at i
        for (int i = n - 3; i >= 0; i--) {
            if (nums[i + 1] - nums[i] ==
                nums[i + 2] - nums[i + 1]) {
                R[i] = R[i + 1] + 1;
            }
        }

        int ans = 2;

        // 1. Existing arithmetic subarrays
        for (int i = 0; i < n; i++) {
            ans = max(ans, max(L[i], R[i]));
        }

        // 2. Replace an element as the left or right boundary
        for (int i = 0; i < n; i++) {
            if (i + 1 < n)
                ans = max(ans, R[i + 1] + 1);

            if (i - 1 >= 0)
                ans = max(ans, L[i - 1] + 1);
        }

        // 3. Replace an element inside the arithmetic subarray
        for (int i = 1; i < n - 1; i++) {
            int sum = nums[i - 1] + nums[i + 1];

            // Replacement must be an integer
            if (sum % 2 != 0)
                continue;

            int d = nums[i + 1] - sum / 2;

            int left = 1, right = 1;

            // Extend the arithmetic subarray to the left
            if (i >= 2 &&
                nums[i - 1] - nums[i - 2] == d) {
                left = L[i - 1];
            }

            // Extend the arithmetic subarray to the right
            if (i + 2 < n &&
                nums[i + 2] - nums[i + 1] == d) {
                right = R[i + 1];
            }

            ans = max(ans, left + 1 + right);
        }

        return min(ans, n);
    }
};
