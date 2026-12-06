class Solution {
    static bool topo(const vector<vector<int>>& adj, vector<int>& indeg, vector<int>& order) {
        int n = adj.size();
        queue<int> q;
        for (int i = 0; i < n; ++i) {
            if (indeg[i] == 0) q.push(i);
        }
        while (!q.empty()) {
            int u = q.front(); q.pop();
            order.push_back(u);
            for (int v : adj[u]) {
                if (--indeg[v] == 0)
                    q.push(v);
            }
        }
        return order.size() == n;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int G = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) group[i] = G++;
        }
        // Build item graph and group graph
        vector<vector<int>> iadj(n), gadj(G);
        vector<int> iin(n, 0), gin(G, 0);

        for (int i = 0; i < n; ++i) {
            for (int b : beforeItems[i]) {
                iadj[b].push_back(i);
                ++iin[i];
                if (group[b] != group[i]) {
                    gadj[group[b]].push_back(group[i]);
                    ++gin[group[i]];
                }
            }
        }

        vector<int> gorder, iorder;
        if (!topo(gadj, gin, gorder) || !topo(iadj, iin, iorder)) return {};

        // Counting sort: reserve a block for each group
        vector<int> cnt(G, 0), off(G, 0);
        for (int i = 0; i < n; ++i) ++cnt[group[i]];
        int s = 0;
        for (int g : gorder) {
            off[g] = s;
            s += cnt[g];
        }
        vector<int> res(n);
        for (int it : iorder) res[off[group[it]]++] = it;
        return res;
    }
};
