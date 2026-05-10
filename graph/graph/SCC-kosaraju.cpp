struct SCC
{ // n
    int n;
    std::vector<std::vector<int>> adj1, adj2;
    std::vector<int> stk, bel;
    std::vector<bool> vis;
    int cnt;
    SCC(int n)
    {
        init(n);
    }
    void init(int n)
    {
        this->n = n;
        adj1.assign(n, {});
        adj2.assign(n, {});
        vis.assign(n, false);
        stk.clear();
        bel.assign(n, -1);
        cnt = 0;
    }
    void add(int u, int v)
    {
        adj1[u].push_back(v);
        adj2[v].push_back(u);
    }
    void dfs1(int u)
    {
        vis[u] = true;
        for (auto v : adj1[u])
        {
            if (!vis[v])
                dfs1(v);
        }
        stk.push_back(u);
    }
    void dfs2(int u)
    {
        bel[u] = cnt;
        for (auto v : adj2[u])
        {
            if (bel[v] == -1)
                dfs2(v);
        }
    }
    std::vector<int> work()
    {
        for (int i = 0; i < n; i++)
        {
            if (!vis[i])
                dfs1(i);
        }
        for (int i = n - 1; i >= 0; i--)
        {
            if (bel[stk[i]] == -1)
            {
                dfs2(stk[i]);
                cnt++;
            }
        }
        return bel;
    }
};