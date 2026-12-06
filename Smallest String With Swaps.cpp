class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length();
        vector<int> pa(n), sz(n);
        ranges::iota(pa, 0);
        auto find = [&](this auto&& find, int x) -> int {
            return x == pa[x] ? x : pa[x] = find(pa[x]);
        };
        auto merge = [&](int x, int y) {
            x = find(x), y = find(y);
            if (x == y) return;
            if (sz[x] < sz[y]) swap(x, y);
            pa[y] = x;
            sz[x] += sz[y];
        };
        for (const auto& p : pairs) merge(p[0], p[1]);
        vector<int> root(n);
        vector<string> ps(n);
        for (int i = 0; i < n; ++i) ps[root[i] = find(i)] += s[i];
        for (auto& p : ps) ranges::sort(p, greater{});
        string ans;
        for (int i = 0; i < n; ++i) {
            ans += ps[root[i]].back();
            ps[root[i]].pop_back();
        }
        return ans;
    }
};