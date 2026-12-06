class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> deg;
        for (auto& p : pairs) {
            adj[p[1]].push_back(p[0]);
            ++deg[p[0]];
            --deg[p[1]];
        }
        int start = pairs[0][1];
        for (auto& [u, d] : deg) {
            if (d == -1) {
                start = u;
                break;
            }
        }
        vector<vector<int>> ans;
        ans.reserve(pairs.size());
        vector<int> st{start};
        while (!st.empty()) {
            auto& edges = adj[st.back()];
            if (edges.empty()) {
                int u = st.back(); st.pop_back();
                if (!st.empty()) ans.push_back({u, st.back()});
            } else {
                st.push_back(edges.back());
                edges.pop_back();
            }
        }
        return ans;
    }
};