struct Tree
{
    int n;
    vector<vector<int>> pa, Max;
    vector<vector<PII>> g;
    vector<int> dep;
    Tree(int n)
    {
        this->n = n;
        g.resize(n + 1);
        pa.resize(n + 1, vector<int>(30));
        Max.resize(n + 1, vector<int>(30));
        dep.resize(n + 1);
    }
    void add(int x, int y, int w = 1)
    {
        g[x].push_back({y, w});
        g[y].push_back({x, w});
    }
    void dfs(int u, int fa)
    {
        pa[u][0] = fa;
        dep[u] = dep[fa] + 1;
        for (int i = 1; (1 << i) <= dep[u]; i++)
        {
            pa[u][i] = pa[pa[u][i - 1]][i - 1];
            Max[u][i] = std::max(Max[u][i - 1], Max[pa[u][i - 1]][i - 1]);
        }
        for (auto e : g[u])
        {
            int v, w;
            tie(v, w) = e;
            if (v == fa)
                continue;
            Max[v][0] = w;
            dfs(v, u);
        }
    }
    void work(int root = 1)
    {
        dep[root] = 0;
        dfs(root, 0);
    }
    int lca(int x, int y)
    {
        if (dep[x] < dep[y])
            swap(x, y);
        while (dep[x] > dep[y])
        {
            int k = __lg(dep[x] - dep[y]);
            x = pa[x][k];
        }
        if (x == y)
            return y;
        for (int k = __lg(dep[x]); k >= 0; k--)
        {
            if (pa[x][k] == pa[y][k])
                continue;
            x = pa[x][k];
            y = pa[y][k];
        }
        return pa[x][0];
    }
    int dis(int x, int y)
    { // w=1
        return dep[x] + dep[y] - 2 * dep[lca(x, y)];
    }
    int maxw(int x, int y)
    {
        auto get = [&](int x, int y) -> int
        {
            int ans = 0;
            if (x == y)
                return ans;
            for (int i = __lg(dep[x]); i >= 0; i--)
            {
                if (dep[pa[x][i]] > dep[y])
                {
                    ans = max(ans, Max[x][i]);
                    x = pa[x][i];
                }
            }
            ans = max(ans, Max[x][0]);
            return ans;
        };
        int fa = lca(x, y);
        return std::max(get(x, fa), get(y, fa));
    }
};