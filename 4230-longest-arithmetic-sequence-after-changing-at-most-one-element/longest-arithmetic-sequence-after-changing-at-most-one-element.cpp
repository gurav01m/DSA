class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        const int N = static_cast<int>(nums.size());
        const int* __restrict p = nums.data();

        int res = 3, l = 0;
        int prev = p[1];
        int d = prev - p[0];

        for (int r = 2; r < N; ++r) {
            const int cur = p[r];
            const int d2 = cur - prev;
            if (d2 == d) {
                prev = cur;
                continue;
            }

            const int two_d = d + d;
            if (r + 1 < N && (p[r + 1] - prev) == two_d) {
                int i = r + 2;
                int i_prev = p[r + 1];
                while (i < N && p[i] - i_prev == d) {
                    i_prev = p[i];
                    ++i;
                }
                if (i - l > res) res = i - l;
                if (i > r + 2) {
                    l = r + 1;
                    r = i - 1;
                    prev = i_prev;
                    if (N - l + 2 <= res) return res;
                    continue;
                }
            } else if (l > 1 && (p[l] - p[l - 2]) == two_d) {
                if (r - l + 2 > res) res = r - l + 2;
            } else {
                if (r - l + 1 > res) res = r - l + 1;
            }

            d = d2;
            l = r - 1;
            prev = cur;
            if (N - l + 2 <= res) return res;
        }

        if (l > 1 && (p[l] - p[l - 2]) == d + d) {
            if (N - l + 2 > res) res = N - l + 2;
        } else {
            const int tail = N - l + (l > 0);
            if (tail > res) res = tail;
        }
        return res;
    }
};