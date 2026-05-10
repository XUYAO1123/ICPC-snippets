struct EBCC
{ // n
    int n;
    std::vector<std::vector<int>> adj;
    std::vector<int> stk;
    std::vector<int> dfn, low, bel;
    int cur, cnt;
    EBCC(int n)
    {
        init(n);
    }
    void init(int n)
    {
        this->n = n;
        adj.assign(n, {});
        dfn.assign(n, -1);
        low.resize(n);
        bel.assign(n, -1);
        stk.clear();
        cur = 0;
        cnt = 0;
    }
    void add(int u, int v)
    {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    // 有重边
    //  void add(int u,int v){
    //      adj[u].push_back({v,idx});
    //      adj[v].push_back({u,idx});
    //      idx++;
    //  }
    void dfs(int u, int p)
    {
        dfn[u] = low[u] = cur++;
        stk.push_back(u);
        for (auto v : adj[u])
        {
            if (v == p)
                continue;
            if (dfn[v] == -1)
            {
                dfs(v, u);
                low[u] = std::min(low[u], low[v]);
            }
            else if (bel[v] == -1 && dfn[v] < dfn[u])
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
            if (dfn[i] == -1)
                dfs(i, -1);
        }
        return bel;
    }
    struct Graph
    {
        int n;
        std::vector<std::pair<int, int>> edges;
        std::vector<int> cntv;
        std::vector<int> cnte;
    };
    Graph compress()
    {
        Graph g;
        g.n = cnt;
        g.cntv.resize(cnt);
        g.cnte.resize(cnt);
        for (int i = 0; i < n; i++)
        {
            g.cntv[bel[i]]++;
            for (auto j : adj[i])
            {
                if (bel[i] < bel[j])
                {
                    g.edges.emplace_back(bel[i], bel[j]);
                }
                else if (i < j)
                {
                    g.cnte[bel[i]]++;
                }
            }
        }
        return g;
    }
};
