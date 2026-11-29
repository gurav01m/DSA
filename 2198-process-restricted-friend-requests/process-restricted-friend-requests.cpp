
class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);

        return parent[x];
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {

        parent.resize(n);
        sz.assign(n, 1);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        vector<bool> ans;

        for (auto &req : requests) {
            int u = req[0];
            int v = req[1];

            int pu = find(u);
            int pv = find(v);

            // Already in the same component
            if (pu == pv) {
                ans.push_back(true);
                continue;
            }

            bool valid = true;

            // Check all restrictions
            for (auto &r : restrictions) {
                int a = find(r[0]);
                int b = find(r[1]);

                // Merging pu and pv would violate this restriction
                if ((a == pu && b == pv) ||
                    (a == pv && b == pu)) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                // Union by size
                if (sz[pu] < sz[pv])
                    swap(pu, pv);

                parent[pv] = pu;
                sz[pu] += sz[pv];
            }

            ans.push_back(valid);
        }

        return ans;
    }
};
