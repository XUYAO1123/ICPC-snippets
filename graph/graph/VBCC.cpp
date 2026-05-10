struct VBCC
{ // n
    int n;
    std::vector<std::vector<int>> adj, bcc;
    std::vector<int> stk;
    std::vector<int> dfn, low;
    std::vector<bool> cut;
    int cur, cnt;
    int root;
    VBCC(int n)
    {
        init(n);
    }
    void init(int n)
    {
        this->n = n;
        adj.assign(n, {});
        dfn.assign(n, -1);
        low.resize(n);
        cut.assign(n, false);
        stk.clear();
        bcc.clear();
        cur = 0;
        cnt = 0;
    }
    void add(int u, int v)
    {
        if (u == v)
            return;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    void dfs(int u)
    {
        dfn[u] = low[u] = cur++;
        if (u == root && adj[u].empty())
        {
            bcc.push_back({u});
            cnt++;
            return;
        }
        stk.push_back(u);
        int num = 0;
        for (auto v : adj[u])
        {
            if (dfn[v] == -1)
            {
                dfs(v);
                low[u] = std::min(low[u], low[v]);
                if (low[v] >= dfn[u])
                {
                    num++;
                    if (u != root || num > 1)
                        cut[u] = true;
                    bcc.push_back({});
                    int p;
                    do
                    {
                        p = stk.back();
                        bcc[cnt].push_back(p);
                        stk.pop_back();
                    } while (p != v);
                    bcc[cnt].push_back(u);
                    cnt++;
                }
            }
            else
            {
                low[u] = std::min(low[u], dfn[v]);
            }
        }
    }
    std::vector<bool> work()
    {
        for (int i = 0; i < n; i++)
        {
            if (dfn[i] == -1)
            {
                root = i;
                dfs(i);
            }
        }
        return cut;
    }
};