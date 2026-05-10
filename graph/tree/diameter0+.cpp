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
    int st, ed;
    int getlen(int root = 1)
    {
        vector<int> dep(n + 1, 0);
        auto dfs = [&](auto self, int u, int fa) -> void
        {
            for (auto e : g[u])
            {
                int v, w;
                tie(v, w) = e;
                if (v == fa)
                    continue;
                dep[v] = dep[u] + w;
                self(self, v, u);
            }
            if (dep[u] > dep[root])
            {
                root = u;
            }
        };
        dfs(dfs, root, 0);
        st = root;
        dep[root] = 0;
        dfs(dfs, root, 0);
        ed = root;
        return dep[root];
    }
};