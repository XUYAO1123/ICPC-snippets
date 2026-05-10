struct SCC
{ // n
    int n;
    std::vector<std::vector<int>> adj;
    std::vector<int> stk1, stk2;
    std::vector<int> low, bel;
    int cnt, cur;
    SCC(int n)
    {
        init(n);
    }
    void init(int n)
    {
        this->n = n;
        adj.assign(n, {});
        low.assign(n, -1);
        bel.assign(n, -1);
        stk1.clear();
        stk2.clear();
        cur = 0;
        cnt = 0;
    }
    void add(int u, int v)
    {
        adj[u].push_back(v);
    }
    void dfs(int u)
    {
        stk1.push_back(u);
        stk2.push_back(u);
        low[u] = cur++;
        for (auto v : adj[u])
        {
            if (low[v] == -1)
            {
                dfs(v);
            }
            else if (bel[v] == -1)
            {
                while (low[stk2.back()] > low[v])
                {
                    stk2.pop_back();
                }
            }
        }
        if (stk2.back() == u)
        {
            stk2.pop_back();
            int v;
            do
            {
                v = stk1.back();
                bel[v] = cnt;
                stk1.pop_back();
            } while (v != u);
            cnt++;
        }
    }
    std::vector<int> work()
    {
        for (int i = 0; i < n; i++)
        {
            if (low[i] != -1)
                continue;
            dfs(i);
        }
        return bel;
    }
};