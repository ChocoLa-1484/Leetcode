class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        vector<int> pa(n);
        ranges::iota(pa, 0);
        auto find = [&](this auto&& find, int x) -> int {
            return x == pa[x] ? x : pa[x] = find(pa[x]);
        };
        vector<bitset<1000>> friends(n), banned(n);
        for (int i = 0; i < n; ++i) friends[i].set(i);
        for (const auto& x : restrictions) {
            int u = x[0], v = x[1];
            banned[u].set(v);
            banned[v].set(u);
        }
        vector<bool> ans;
        ans.reserve(requests.size());
        for (const auto& x : requests) {
            int u = find(x[0]), v = find(x[1]);
            bool ok = (friends[u] & banned[v]).none();
            if (ok) {
                pa[v] = u;
                friends[u] |= friends[v];
                banned[u] |= banned[v];
            }
            ans.push_back(ok);
        }
        return ans;
    }
};