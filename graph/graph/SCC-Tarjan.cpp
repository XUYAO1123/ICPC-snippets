struct SCC
{ // n
    int n;
    std::vector<std::vector<int>> adj;
    std::vector<int> stk;
    std::vector<int> dfn, low, bel;
    int cnt, cur;
    SCC(int n)
    {
        init(n);
    }
    void init(int n)
    {
        this->n = n;
        adj.assign(n, {});
        dfn.assign(n, -1);
        low.assign(n, 0);
        bel.assign(n, -1);
        stk.clear();
        cur = 0;
        cnt = 0;
    }
    void add(int u, int v)
    {
        adj[u].push_back(v);
    }
    void dfs(int u)
    {
        dfn[u] = low[u] = cur++;
        stk.push_back(u);
        for (auto v : adj[u])
        {
            if (dfn[v] == -1)
            {
                dfs(v);
                low[u] = std::min(low[u], low[v]);
            }
            else if (bel[v] == -1)
            {
                low[u] = std::min(low[u], dfn[v]);
            }
        }
        if (dfn[u] == low[u])
        {
            int v;
            do
            {
                v = stk.back();
                bel[v] = cnt;
                stk.pop_back();
            } while (v != u);
            cnt++;
        }
    }
    std::vector<int> work()
    {
        for (int i = 0; i < n; i++)
        {
            if (dfn[i] != -1)
                continue;
            dfs(i);
        }
        return bel;
    }
};