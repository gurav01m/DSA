class Solution {
    int memo[41][41][2005];
    string s1, s2;
    int n1, n2;

    bool dfs(int i, int j, int diff) {
        if (i == n1 && j == n2) {
            return diff == 0;
        }
        
        int& res = memo[i][j][diff + 1000];
        if (res != -1) {
            return res;
        }

        // Case 1: s1[i] is a digit -> try all valid numeric groupings (1 to 3 digits)
        if (i < n1 && isdigit(s1[i])) {
            int val = 0;
            for (int k = i; k < n1 && isdigit(s1[k]); ++k) {
                val = val * 10 + (s1[k] - '0');
                if (dfs(k + 1, j, diff + val)) {
                    return res = 1;
                }
            }
            return res = 0;
        }

        // Case 2: s2[j] is a digit -> try all valid numeric groupings (1 to 3 digits)
        if (j < n2 && isdigit(s2[j])) {
            int val = 0;
            for (int k = j; k < n2 && isdigit(s2[k]); ++k) {
                val = val * 10 + (s2[k] - '0');
                if (dfs(i, k + 1, diff - val)) {
                    return res = 1;
                }
            }
            return res = 0;
        }

        // Case 3: Both pointers are at letters (or one is at the end of the string)
        if (diff == 0) {
            if (i < n1 && j < n2 && s1[i] == s2[j]) {
                return res = dfs(i + 1, j + 1, 0);
            }
        } else if (diff > 0) {
            // s1 is ahead; consume 1 wildcard unit to match s2[j]
            if (j < n2) {
                return res = dfs(i, j + 1, diff - 1);
            }
        } else {
            // s2 is ahead; consume 1 wildcard unit to match s1[i]
            if (i < n1) {
                return res = dfs(i + 1, j, diff + 1);
            }
        }

        return res = 0;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        this->s1 = s1;
        this->s2 = s2;
        n1 = s1.size();
        n2 = s2.size();
        memset(memo, -1, sizeof(memo));
        return dfs(0, 0, 0);
    }
};
