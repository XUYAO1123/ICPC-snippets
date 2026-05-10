struct Tree
{
    int n;
    vector<vector<PII>> g;
    Tree(int n)
    {
        this->n = n;
        g.resize(n + 1);
    }
    void add(int x, int y, int w = 1)
    {
        g[x].push_back({y, w});
        g[y].push_back({x, w});
    }
    int getlen(int root = 1)
    {
        int ans = numeric_limits<int>::lowest();
        auto dfs = [&](auto self, int u, int fa) -> int
        {
            int dist = 0, d1 = 0, d2 = 0;
            for (auto e : g[u])
            {
                int v, w;
                tie(v, w) = e;
                if (v == fa)
                    continue;
                int d = self(self, v, u) + w;
                dist = std::max(dist, d);
                if (d >= d1)
                    d2 = d1, d1 = d;
                else if (d > d2)
                    d2 = d;
            }
            ans = std::max(ans, d1 + d2);
            return dist;
        };
        dfs(dfs, root, 0);
        return ans;
    }
};