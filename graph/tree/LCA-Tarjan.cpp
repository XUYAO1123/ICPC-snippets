struct Tree
{
    int n;
    vector<int> ans;
    vector<vector<PII>> g, query;
    vector<bool> vis;
    DSU dsu;
    Tree(int n)
    {
        this->n = n;
        g.resize(n + 1);
        query.resize(n + 1);
        dsu.init(n + 1);
        vis.assign(n + 1, false);
    }
    void add(int x, int y, int w = 1)
    {
        g[x].push_back({y, w});
        g[y].push_back({x, w});
    }
    void addquery(int x, int y, int idx)
    {
        query[x].push_back({y, idx});
        query[y].push_back({x, idx});
        ans.push_back(-1);
    }
    void tarjan(int u)
    {
        vis[u] = true;
        for (auto e : g[u])
        {
            int v, w;
            tie(v, w) = e;
            if (vis[v])
                continue;
            tarjan(v);
            dsu.merge(u, v);
        }
        for (auto e : query[u])
        {
            int v, idx;
            tie(v, idx) = e;
            if (vis[v])
                ans[idx] = dsu.find(v);
        }
    }
    void work(int root = 1) { tarjan(root); }
    void output()
    {
        for (auto e : ans)
            std::cout << e << '\n';
    }
};