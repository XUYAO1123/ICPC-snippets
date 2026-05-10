struct KM
{
    int n, m;
    std::vector<std::vector<int>> g;
    std::vector<int> match;
    KM(int n, int m)
    {
        this->n = n;
        this->m = m;
        g.assign(n, {});
        match.assign(m, -1);
    }
    void add(int u, int v)
    {
        g[u].push_back(v);
    }
    int work()
    {
        int ans = 0;
        for (int i = 0; i < n; i++)
        {
            std::vector<bool> vis(m, false);
            auto dfs = [&](auto self, int u) -> bool
            {
                for (auto v : g[u])
                {
                    if (vis[v])
                        continue;
                    vis[v] = true;
                    if (match[v] == -1 || self(self, match[v]))
                    {
                        match[v] = u;
                        return true;
                    }
                }
                return false;
            };
            if (dfs(dfs, i))
                ans++;
        }
        return ans;
    }
};